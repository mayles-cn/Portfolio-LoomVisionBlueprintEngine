#include "DragableTreeOfNodes.h"
#include "StyleSettings.h"

#include <QDrag>
#include <QCollator>
#include <QHBoxLayout>
#include <QListWidget>
#include <QMimeData>
#include <QPainter>
#include <algorithm>
#include <QtNodes/internal/NodeDelegateModelRegistry.hpp>

namespace {

const QStringList kNodeCategoryOrder = {
    QStringLiteral("输入源"),
    QStringLiteral("输出源"),
    QStringLiteral("变量输入"),
    QStringLiteral("函数体"),
    QStringLiteral("图像转换"),
    QStringLiteral("颜色操作"),
    QStringLiteral("形态学操作"),
    QStringLiteral("特征检测"),
    QStringLiteral("神经网络"),
    QStringLiteral("图像绘制与几何"),
    QStringLiteral("视频处理"),
    QStringLiteral("常量与基础运算"),
};

int categoryOrderIndex(const QString& category)
{
    const int index = kNodeCategoryOrder.indexOf(category);
    return index >= 0 ? index : kNodeCategoryOrder.size();
}

class NodePaletteList final : public QListWidget {
public:
    explicit NodePaletteList(QWidget* parent = nullptr)
        : QListWidget(parent)
    {
        setDragEnabled(true);
        setSelectionMode(QAbstractItemView::SingleSelection);
        setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
        setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        setFrameShape(QFrame::NoFrame);
    }

protected:
    void startDrag(Qt::DropActions supportedActions) override
    {
        QListWidgetItem* item = currentItem();
        if (!item) {
            return;
        }

        const QString nodeName = item->data(Qt::UserRole).toString().trimmed();
        if (nodeName.isEmpty()) {
            return;
        }

        auto* mimeData = new QMimeData();
        mimeData->setText(nodeName);

        auto* drag = new QDrag(this);
        drag->setMimeData(mimeData);

        const int horizontalPadding = 12;
        const int verticalPadding = 6;
        const QSize textSize = fontMetrics().size(Qt::TextSingleLine, nodeName);
        QPixmap dragPixmap(textSize.width() + horizontalPadding * 2,
                           textSize.height() + verticalPadding * 2);
        dragPixmap.fill(Qt::transparent);

        QPainter painter(&dragPixmap);
        painter.setRenderHint(QPainter::Antialiasing, true);
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(61, 139, 253, 220));
        painter.drawRoundedRect(dragPixmap.rect().adjusted(0, 0, -1, -1), 8, 8);
        painter.setPen(QColor("#ffffff"));
        painter.drawText(dragPixmap.rect(), Qt::AlignCenter, nodeName);
        painter.end();

        drag->setPixmap(dragPixmap);
        drag->setHotSpot(QPoint(dragPixmap.width() / 2, dragPixmap.height() / 2));
        drag->exec(supportedActions);
    }
};

} // namespace

DragableTreeOfNodes::DragableTreeOfNodes(QWidget* parent)
    : QWidget(parent)
{
    const auto& style = AppStyle::current();

    setObjectName("nodesLibraryWidget");

    auto* rootLayout = new QHBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(12);

    m_groupList = new QListWidget(this);
    m_groupList->setObjectName("nodesCategoryList");
    m_groupList->setSelectionMode(QAbstractItemView::SingleSelection);
    m_groupList->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_groupList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_groupList->setFrameShape(QFrame::NoFrame);
    m_groupList->setFixedWidth(style.nodeCategoryListWidth);
    rootLayout->addWidget(m_groupList);

    auto* rightPanel = new QWidget(this);
    auto* rightPanelLayout = new QVBoxLayout(rightPanel);
    rightPanelLayout->setContentsMargins(0, 0, 0, 0);
    rightPanelLayout->setSpacing(0);

    m_nodeList = new NodePaletteList(rightPanel);
    m_nodeList->setObjectName("nodesEntryList");
    rightPanelLayout->addWidget(m_nodeList, 1);

    rootLayout->addWidget(rightPanel, 1);

    connect(m_groupList,
            &QListWidget::currentItemChanged,
            this,
            [this](QListWidgetItem* current, QListWidgetItem*) {
        if (!current) {
            m_nodeList->clear();
            return;
        }
        showGroup(current->data(Qt::UserRole).toString());
    });
}

DragableTreeOfNodes::~DragableTreeOfNodes() = default;

void DragableTreeOfNodes::fillTreeWidget(
    const std::shared_ptr<QtNodes::NodeDelegateModelRegistry>& registers)
{
    m_mapGroupNames.clear();
    m_groupList->clear();
    m_nodeList->clear();

    const auto mapRegister = registers->registeredModelsCategoryAssociation();
    for (auto it = mapRegister.begin(); it != mapRegister.end(); ++it) {
        const QString group = it->second;
        const QString name = it->first;
        m_mapGroupNames[group].append(name);
    }

    QStringList groups = m_mapGroupNames.keys();
    QCollator collator;
    collator.setCaseSensitivity(Qt::CaseInsensitive);
    std::sort(groups.begin(), groups.end(), [&collator](const QString& a, const QString& b) {
        const int aIndex = categoryOrderIndex(a);
        const int bIndex = categoryOrderIndex(b);
        if (aIndex != bIndex) {
            return aIndex < bIndex;
        }
        return collator.compare(a, b) < 0;
    });

    for (const QString& group : groups) {
        QStringList& names = m_mapGroupNames[group];
        names.removeDuplicates();
        std::sort(names.begin(), names.end(), [&collator](const QString& a, const QString& b) {
            return collator.compare(a, b) < 0;
        });

        auto* groupItem = new QListWidgetItem(group, m_groupList);
        groupItem->setData(Qt::UserRole, group);
    }

    if (!groups.isEmpty()) {
        m_groupList->setCurrentRow(0);
        showGroup(groups.first());
    }
}

int DragableTreeOfNodes::topLevelItemCount() const
{
    return m_mapGroupNames.size();
}

void DragableTreeOfNodes::showGroup(const QString& groupName)
{
    m_nodeList->clear();

    const auto it = m_mapGroupNames.constFind(groupName);
    if (it == m_mapGroupNames.constEnd()) {
        return;
    }

    for (const QString& nodeName : it.value()) {
        auto* item = new QListWidgetItem(nodeName, m_nodeList);
        item->setData(Qt::UserRole, nodeName);
        item->setToolTip(nodeName);
    }

    if (m_nodeList->count() > 0) {
        m_nodeList->setCurrentRow(0);
    }
}

void DragableTreeOfNodes::filterNodes(const QString& text)
{
    m_currentFilter = text.trimmed();
    if (m_currentFilter.isEmpty()) {
        QListWidgetItem* currentGroupItem = m_groupList->currentItem();
        if (currentGroupItem) {
            showGroup(currentGroupItem->data(Qt::UserRole).toString());
        } else if (m_groupList->count() > 0) {
            m_groupList->setCurrentRow(0);
            showGroup(m_groupList->item(0)->data(Qt::UserRole).toString());
        } else {
            m_nodeList->clear();
        }
        return;
    }

    showFilteredResults(m_currentFilter);
}

void DragableTreeOfNodes::showFilteredResults(const QString& filter)
{
    m_nodeList->clear();

    QCollator collator;
    collator.setCaseSensitivity(Qt::CaseInsensitive);
    QStringList matchedGroups = m_mapGroupNames.keys();
    std::sort(matchedGroups.begin(),
              matchedGroups.end(),
              [&collator](const QString& a, const QString& b) { return collator.compare(a, b) < 0; });

    for (const QString& groupName : matchedGroups) {
        const QStringList nodes = m_mapGroupNames.value(groupName);
        for (const QString& nodeName : nodes) {
            if (!nodeName.contains(filter, Qt::CaseInsensitive)
                && !groupName.contains(filter, Qt::CaseInsensitive)) {
                continue;
            }

            const QString label = QStringLiteral("[%1] %2").arg(groupName, nodeName);
            auto* item = new QListWidgetItem(label, m_nodeList);
            item->setData(Qt::UserRole, nodeName);
            item->setToolTip(label);
        }
    }

    if (m_nodeList->count() > 0) {
        m_nodeList->setCurrentRow(0);
    }
}

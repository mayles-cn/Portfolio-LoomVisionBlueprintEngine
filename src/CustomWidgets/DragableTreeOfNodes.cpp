#include "DragableTreeOfNodes.h"
#include "StyleSettings.h"

#include <QDrag>
#include <QHBoxLayout>
#include <QListWidget>
#include <QMimeData>
#include <QPainter>
#include <QtNodes/internal/NodeDelegateModelRegistry.hpp>

namespace {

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
    groups.sort(Qt::CaseInsensitive);
    for (const QString& group : groups) {
        QStringList& names = m_mapGroupNames[group];
        names.removeDuplicates();
        names.sort(Qt::CaseInsensitive);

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

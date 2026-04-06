#ifndef DRAGABLETREEOFNODES_H
#define DRAGABLETREEOFNODES_H

#include <QMap>
#include <QStringList>
#include <QWidget>
#include <memory>

namespace QtNodes {
    class NodeDelegateModelRegistry;
}

class QListWidget;

class DragableTreeOfNodes final : public QWidget {
    Q_OBJECT

public:
    explicit DragableTreeOfNodes(QWidget* parent = nullptr);

    ~DragableTreeOfNodes() override;

    void fillTreeWidget(const std::shared_ptr<QtNodes::NodeDelegateModelRegistry>& registers);

    QMap<QString, QStringList> getMapGroupNames() const { return m_mapGroupNames; }
    int topLevelItemCount() const;

public slots:
    void filterNodes(const QString& text);

private:
    void showGroup(const QString& groupName);
    void showFilteredResults(const QString& filter);

private:
    QListWidget* m_groupList = nullptr;
    QListWidget* m_nodeList = nullptr;
    QMap<QString, QStringList> m_mapGroupNames;
    QString m_currentFilter;
};


#endif //DRAGABLETREEOFNODES_H

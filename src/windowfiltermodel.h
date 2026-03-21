#include <QSortFilterProxyModel>
#include <QQmlEngine>
#include <QAbstractItemModel>
#include "workspacefiltermodel.h"

class WindowFilterModel : public QSortFilterProxyModel
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(WorkspaceFilterModel* workspaceModel READ workspaceModel WRITE setWorkspaceModel NOTIFY workspaceModelChanged)
    Q_PROPERTY(quint64 targetWorkspaceId READ targetWorkspaceId WRITE setTargetWorkspaceId NOTIFY targetWorkspaceIdChanged)
    Q_PROPERTY(quint64 activeWindowId READ activeWindowId NOTIFY activeWindowIdChanged)

public:
    explicit WindowFilterModel(QObject* parent = nullptr) : QSortFilterProxyModel(parent), m_targetWorkspaceId(0), m_activeWindowId(-1) {}
    WorkspaceFilterModel* workspaceModel();
    void setWorkspaceModel(WorkspaceFilterModel* model);
    quint64 targetWorkspaceId() const;
    void setTargetWorkspaceId(const quint64 workspaceId);
    quint64 activeWindowId() const;

signals:
    void workspaceModelChanged();
    void targetWorkspaceIdChanged();
    void activeWindowIdChanged();

protected:
    bool filterAcceptsRow(int source_row, const QModelIndex &source_parent) const override;
    void handleWorkspaceDataChanged();

private:
    quint64 m_targetWorkspaceId;
    WorkspaceFilterModel* m_workspaceModel = nullptr;
    quint64 m_activeWindowId;
    void updateActiveWindowId();
};

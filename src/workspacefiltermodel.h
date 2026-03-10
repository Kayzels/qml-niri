#include <QSortFilterProxyModel>
#include <QQmlEngine>
#include <QAbstractItemModel>
#include "workspacemodel.h"

class WorkspaceFilterModel : public QSortFilterProxyModel
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(WorkspaceModel* workspaceModel READ workspaceModel WRITE setWorkspaceModel NOTIFY workspaceModelChanged)
    Q_PROPERTY(QString targetOutput READ targetOutput WRITE setTargetOutput NOTIFY targetOutputChanged)
    Q_PROPERTY(quint64 activeWindowId READ activeWindowId NOTIFY activeWindowIdChanged)

public:
    explicit WorkspaceFilterModel(QObject* parent = nullptr) : QSortFilterProxyModel(parent), m_targetOutput(""), m_activeWindowId(-1) {}
    WorkspaceModel* workspaceModel();
    void setWorkspaceModel(WorkspaceModel* model);
    QString targetOutput() const;
    void setTargetOutput(const QString& output);
    quint64 activeWindowId() const;

signals:
    void workspaceModelChanged();
    void targetOutputChanged();
    void activeWindowIdChanged();

protected:
    bool filterAcceptsRow(int source_row, const QModelIndex &source_parent) const override;
    void handleWorkspaceDataChanged();

private:
    QString m_targetOutput;
    WorkspaceModel* m_workspaceModel = nullptr;
    quint64 m_activeWindowId;
    void updateActiveWindowId();
};

#pragma once

#include <QSortFilterProxyModel>
#include <QQmlEngine>
#include <QAbstractItemModel>

class WorkspaceFilterModel: public QSortFilterProxyModel
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QString targetOutput READ targetOutput WRITE setTargetOutput NOTIFY targetOutputChanged)
    Q_PROPERTY(quint64 activeWorkspaceId READ activeWorkspaceId NOTIFY activeWorkspaceIdChanged)

public:
    explicit WorkspaceFilterModel(QObject* parent = nullptr) : QSortFilterProxyModel(parent), m_targetOutput(""), m_activeWorkspaceId(0) {}
    QString targetOutput() const;
    void setTargetOutput(const QString& output);
    quint64 activeWorkspaceId() const;
    void setSourceModel(QAbstractItemModel* sourceModel) override;

signals:
    void targetOutputChanged();
    void activeWorkspaceIdChanged();

protected:
    bool filterAcceptsRow(int source_row, const QModelIndex &source_parent) const override;
    void handleSourceDataChanged(const QModelIndex& topLeft, const QModelIndex& bottomRight, const QList<int>& roles);

private:
    QString m_targetOutput;
    quint64 m_activeWorkspaceId;
    void updateActiveWorkspaceId();
};

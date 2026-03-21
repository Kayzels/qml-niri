#include <QAbstractItemModel>
#include <QSortFilterProxyModel>
#include "workspacefiltermodel.h"
#include "workspacemodel.h"

QString WorkspaceFilterModel::targetOutput() const {
    return m_targetOutput;
}

void WorkspaceFilterModel::setTargetOutput(const QString& output) {
    if (m_targetOutput == output) {
        return;
    }
    beginFilterChange();
    m_targetOutput = output;
    emit targetOutputChanged();
    updateActiveWorkspaceId();
    endFilterChange();
}

quint64 WorkspaceFilterModel::activeWorkspaceId() const {
    return m_activeWorkspaceId;
}

void WorkspaceFilterModel::setSourceModel(QAbstractItemModel* sourceModel) {
    if (this->sourceModel() == sourceModel) return;

    if (this->sourceModel()) {
        disconnect(this->sourceModel(), &QAbstractItemModel::dataChanged,
                   this, &WorkspaceFilterModel::handleSourceDataChanged);
        disconnect(this->sourceModel(), &QAbstractItemModel::modelReset,
                   this, &WorkspaceFilterModel::updateActiveWorkspaceId);
    }

    QSortFilterProxyModel::setSourceModel(sourceModel);

    if (sourceModel) {
        connect(sourceModel, &QAbstractItemModel::dataChanged,
                this, &WorkspaceFilterModel::handleSourceDataChanged);
        connect(sourceModel, &QAbstractItemModel::modelReset,
                this, &WorkspaceFilterModel::updateActiveWorkspaceId);
        updateActiveWorkspaceId();
    }
}

void WorkspaceFilterModel::handleSourceDataChanged(const QModelIndex& topLeft, const QModelIndex& bottomRight, const QList<int>& roles) {
    if (roles.isEmpty() || roles.contains(WorkspaceModel::IsActiveRole)) {
        updateActiveWorkspaceId();
    }
}

void WorkspaceFilterModel::updateActiveWorkspaceId() {
    auto *src = sourceModel();
    if (!src) {
        return;
    }
    quint64 newActiveWorkspaceId = 0;

    for (int i = 0; i < src->rowCount(); ++i) {
        QModelIndex idx = src->index(i, 0);
        bool isActive = src->data(idx, WorkspaceModel::IsActiveRole).toBool();
        if (isActive) {
            newActiveWorkspaceId = src->data(idx, WorkspaceModel::IdRole).toLongLong();
            break;
        }
    }

    if (newActiveWorkspaceId != m_activeWorkspaceId) {
        m_activeWorkspaceId = newActiveWorkspaceId;
        emit activeWorkspaceIdChanged();
    }
}

bool WorkspaceFilterModel::filterAcceptsRow(int source_row, const QModelIndex &source_parent) const {
    QModelIndex idx = sourceModel()->index(source_row, 0);
    QString wsOutput = sourceModel()->data(idx, WorkspaceModel::OutputRole).toString();
    return wsOutput == m_targetOutput;
}

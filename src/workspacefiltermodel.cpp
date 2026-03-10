#include <QAbstractItemModel>
#include "workspacefiltermodel.h"
#include "windowmodel.h"
#include "workspacemodel.h"

WorkspaceModel* WorkspaceFilterModel::workspaceModel() {
    return m_workspaceModel;
}

void WorkspaceFilterModel::setWorkspaceModel(WorkspaceModel* model) {
    if (m_workspaceModel == model) {
        return;
    }
    beginFilterChange();
    if (m_workspaceModel) {
        m_workspaceModel->disconnect(this);
    }
    m_workspaceModel = model;
    if (m_workspaceModel) {
        connect(m_workspaceModel, &QAbstractItemModel::dataChanged,
                this, &WorkspaceFilterModel::handleWorkspaceDataChanged);
        connect(m_workspaceModel, &QAbstractItemModel::modelReset,
                this, &WorkspaceFilterModel::handleWorkspaceDataChanged);
    }
    emit workspaceModelChanged();
    updateActiveWindowId();
    endFilterChange();
}

void WorkspaceFilterModel::handleWorkspaceDataChanged() {
    beginFilterChange();
    updateActiveWindowId();
    endFilterChange();
}

void WorkspaceFilterModel::updateActiveWindowId() {
    quint64 newActiveWindowId = 0;

    if (m_workspaceModel && !m_targetOutput.isEmpty()) {
        for (int i = 0; i < m_workspaceModel->rowCount(); ++i) {
            QModelIndex idx = m_workspaceModel->index(i, 0);
            QString output = m_workspaceModel->data(idx, WorkspaceModel::OutputRole).toString();
            bool isActive = m_workspaceModel->data(idx, WorkspaceModel::IsActiveRole).toBool();

            if (output == m_targetOutput && isActive) {
                newActiveWindowId = m_workspaceModel->data(idx, WorkspaceModel::ActiveWindowIdRole).toULongLong();
                break;
            }
        }
    }

    if (m_activeWindowId != newActiveWindowId) {
        m_activeWindowId = newActiveWindowId;
        emit activeWindowIdChanged();
    }
}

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
    updateActiveWindowId();
    endFilterChange();
}

quint64 WorkspaceFilterModel::activeWindowId() const {
    return m_activeWindowId;
}

bool WorkspaceFilterModel::filterAcceptsRow(int source_row, const QModelIndex& source_parent) const {
    if (!m_workspaceModel || m_targetOutput.isEmpty() || !sourceModel()) {
        return false;
    }

    QModelIndex windowIdx = sourceModel()->index(source_row, 0, source_parent);
    quint64 workspaceId = sourceModel()->data(windowIdx, WindowModel::WorkspaceIdRole).toULongLong();

    for (int i = 0; i < m_workspaceModel->rowCount(); ++i) {
        QModelIndex wsIdx = m_workspaceModel->index(i, 0);
        if (m_workspaceModel->data(wsIdx, WorkspaceModel::IdRole).toULongLong() == workspaceId) {
            QString wsOutput = m_workspaceModel->data(wsIdx, WorkspaceModel::OutputRole).toString();
            bool wsActive = m_workspaceModel->data(wsIdx, WorkspaceModel::IsActiveRole).toBool();
            return (wsOutput == m_targetOutput && wsActive);
        }
    }

    return false;
}

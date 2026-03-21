#include <QAbstractItemModel>
#include "windowfiltermodel.h"
#include "windowmodel.h"
#include "workspacemodel.h"
#include "workspacefiltermodel.h"

WorkspaceFilterModel* WindowFilterModel::workspaceModel() {
    return m_workspaceModel;
}

void WindowFilterModel::setWorkspaceModel(WorkspaceFilterModel* model) {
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
                this, &WindowFilterModel::handleWorkspaceDataChanged);
        connect(m_workspaceModel, &QAbstractItemModel::modelReset,
                this, &WindowFilterModel::handleWorkspaceDataChanged);
    }
    emit workspaceModelChanged();
    updateActiveWindowId();
    endFilterChange();
}

void WindowFilterModel::handleWorkspaceDataChanged() {
    beginFilterChange();
    updateActiveWindowId();
    endFilterChange();
}

void WindowFilterModel::updateActiveWindowId() {
    quint64 newActiveWindowId = 0;

    if (m_workspaceModel && m_targetWorkspaceId != 0) {
        for (int i = 0; i < m_workspaceModel->rowCount(); ++i) {
            QModelIndex idx = m_workspaceModel->index(i, 0);
            bool isActive = m_workspaceModel->data(idx, WorkspaceModel::IsActiveRole).toBool();

            if (isActive) {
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

quint64 WindowFilterModel::targetWorkspaceId() const {
    return m_targetWorkspaceId;
}

void WindowFilterModel::setTargetWorkspaceId(const quint64 workspaceId) {
    if (m_targetWorkspaceId == workspaceId) {
        return;
    }
    beginFilterChange();
    m_targetWorkspaceId = workspaceId;
    emit targetWorkspaceIdChanged();
    updateActiveWindowId();
    endFilterChange();
}

quint64 WindowFilterModel::activeWindowId() const {
    return m_activeWindowId;
}

bool WindowFilterModel::filterAcceptsRow(int source_row, const QModelIndex& source_parent) const {
    if (!m_workspaceModel || m_targetWorkspaceId == 0 || !sourceModel()) {
        return false;
    }

    QModelIndex windowIdx = sourceModel()->index(source_row, 0, source_parent);
    quint64 workspaceId = sourceModel()->data(windowIdx, WindowModel::WorkspaceIdRole).toULongLong();

    return workspaceId == m_targetWorkspaceId;
}

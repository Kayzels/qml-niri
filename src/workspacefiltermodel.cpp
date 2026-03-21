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
    endFilterChange();
}

bool WorkspaceFilterModel::filterAcceptsRow(int source_row, const QModelIndex &source_parent) const {
    QModelIndex idx = sourceModel()->index(source_row, 0);
    QString wsOutput = sourceModel()->data(idx, WorkspaceModel::OutputRole).toString();
    return wsOutput == m_targetOutput;
}

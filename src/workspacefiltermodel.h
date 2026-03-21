#include <QSortFilterProxyModel>
#include <QQmlEngine>

class WorkspaceFilterModel: public QSortFilterProxyModel
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QString targetOutput READ targetOutput WRITE setTargetOutput NOTIFY targetOutputChanged)

public:
    explicit WorkspaceFilterModel(QObject* parent = nullptr) : QSortFilterProxyModel(parent), m_targetOutput("") {}
    QString targetOutput() const;
    void setTargetOutput(const QString& output);

signals:
    void targetOutputChanged();

protected:
    bool filterAcceptsRow(int source_row, const QModelIndex &source_parent) const override;

private:
    QString m_targetOutput;
};

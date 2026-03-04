#pragma once

#include <QAbstractListModel>
#include <QJsonObject>
#include <QQmlEngine>
#include <qtmetamacros.h>

class Workspace : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(quint64 id MEMBER id CONSTANT)
    Q_PROPERTY(quint8 index MEMBER index NOTIFY indexChanged)
    Q_PROPERTY(QString name MEMBER name CONSTANT)
    Q_PROPERTY(QString output MEMBER output NOTIFY outputChanged)
    Q_PROPERTY(bool isActive MEMBER isActive NOTIFY isActiveChanged)
    Q_PROPERTY(bool isFocused MEMBER isFocused NOTIFY isFocusedChanged)
    Q_PROPERTY(bool isUrgent MEMBER isUrgent NOTIFY isUrgentChanged)
    Q_PROPERTY(quint64 activeWindowId MEMBER activeWindowId NOTIFY activeWindowIdChanged)

public:
    explicit Workspace(QObject *parent = nullptr)
        : QObject(parent), id(-1), index(-1), name(""), output(""), isActive(false),
          isFocused(false), isUrgent(false), activeWindowId(-1) {}

    quint64 id;
    quint8 index;
    QString name;
    QString output;
    bool isActive;
    bool isFocused;
    bool isUrgent;
    quint64 activeWindowId;

signals:
    void indexChanged();
    void outputChanged();
    void isActiveChanged();
    void isFocusedChanged();
    void isUrgentChanged();
    void activeWindowIdChanged();
};

class WorkspaceModel : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)
    Q_PROPERTY(int maxCount READ maxCount WRITE setMaxCount NOTIFY maxCountChanged)

public:
    enum WorkspaceRoles {
        IdRole = Qt::UserRole + 1,
        IndexRole,
        NameRole,
        OutputRole,
        IsActiveRole,
        IsFocusedRole,
        IsUrgentRole,
        ActiveWindowIdRole
    };

    explicit WorkspaceModel(QObject *parent = nullptr);
    ~WorkspaceModel();

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;
    int maxCount() const;
    void setMaxCount(int maxCount);

    Q_INVOKABLE QVariantMap get(int row);

public slots:
    void handleEvent(const QJsonObject &event);

signals:
    void countChanged();
    void maxCountChanged();

private:
    void handleWorkspacesChanged(const QJsonArray &workspaces);
    void handleWorkspaceActivated(quint64 id, bool focused);
    void handleWorkspaceUrgencyChanged(quint64 id, bool urgent);
    void handleWorkspaceActiveWindowChanged(quint64 workspaceId, const QJsonValue &activeWindowId);

    Workspace * parseWorkspace(const QJsonObject &obj);
    int findWorkspaceIndex(quint64 id) const;

    QList<Workspace *> m_workspaces;
    int m_maxCount = INT_MAX;
};

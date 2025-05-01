#ifndef USER_H
#define USER_H
#include <QString>
using namespace std;
class user
{
public:
    user(QString User, QString id, QString pass, QString first, QString last, QString r);
    virtual ~user() {}
    QString getUsername() const;
    QString getPassword() const;
    QString getFirstName() const;
    QString getLastName() const;
    QString getID() const;
    QString getRole() const;

protected:
    QString username;
    QString ID;
    QString password;
    QString firstName;
    QString lastName;
    QString role;
};

#endif // USER_H

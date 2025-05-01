#include "user.h"

user::user(QString User, QString id, QString pass, QString first, QString last, QString r)
{
    username = User;
    ID = id;
    password = pass;
    firstName = first;
    lastName = last;
    role = r;
}

QString user::getFirstName() const{return firstName;}

QString user::getLastName() const{return lastName;}

QString user::getID() const{return ID;}

QString user::getUsername() const{return username;}

QString user::getPassword() const{return password;}

QString user::getRole() const{return role;}



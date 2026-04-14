// Student.cpp
// 学生类实现

#include "Student.h"

Student::Student()
    : m_age(0)
{
}

Student::Student(const QString &id, const QString &name, int age, const QString &major)
    : m_id(id), m_name(name), m_age(age), m_major(major)
{
}

QString Student::getId() const
{
    return m_id;
}

QString Student::getName() const
{
    return m_name;
}

int Student::getAge() const
{
    return m_age;
}

QString Student::getMajor() const
{
    return m_major;
}

void Student::setId(const QString &id)
{
    m_id = id;
}

void Student::setName(const QString &name)
{
    m_name = name;
}

void Student::setAge(int age)
{
    m_age = age;
}

void Student::setMajor(const QString &major)
{
    m_major = major;
}
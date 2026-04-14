// StudentManager.cpp
// 学生管理类实现

#include "StudentManager.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

StudentManager::StudentManager()
{
    // 可在此处加载默认文件
}

bool StudentManager::addStudent(const Student &student)
{
    // 检查学号是否已存在
    for (const auto &s : m_students) {
        if (s.getId() == student.getId()) {
            return false; // 学号重复
        }
    }
    m_students.append(student);
    return true;
}

bool StudentManager::removeStudent(const QString &id)
{
    for (int i = 0; i < m_students.size(); ++i) {
        if (m_students[i].getId() == id) {
            m_students.removeAt(i);
            return true;
        }
    }
    return false; // 未找到
}

bool StudentManager::updateStudent(const QString &id, const Student &newStudent)
{
    for (auto &student : m_students) {
        if (student.getId() == id) {
            student = newStudent;
            return true;
        }
    }
    return false;
}

Student StudentManager::findStudent(const QString &id) const
{
    for (const auto &s : m_students) {
        if (s.getId() == id) {
            return s;
        }
    }
    return Student(); // 返回空对象表示未找到
}

QList<Student> StudentManager::getAllStudents() const
{
    return m_students;
}

bool StudentManager::loadFromFile(const QString &filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    m_students.clear();
    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList fields = line.split(',');
        if (fields.size() == 4) {
            QString id = fields[0];
            QString name = fields[1];
            int age = fields[2].toInt();
            QString major = fields[3];
            m_students.append(Student(id, name, age, major));
        }
    }
    file.close();
    return true;
}

bool StudentManager::saveToFile(const QString &filename) const
{
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream out(&file);
    for (const auto &student : m_students) {
        out << student.getId() << ","
            << student.getName() << ","
            << student.getAge() << ","
            << student.getMajor() << "\n";
    }
    file.close();
    return true;
}
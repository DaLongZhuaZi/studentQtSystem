// StudentManager.h
// 学生管理类：负责增删查改和文件持久化

#ifndef STUDENTMANAGER_H
#define STUDENTMANAGER_H

#include "Student.h"
#include <QList>
#include <QString>

class StudentManager
{
public:
    StudentManager();

    // 添加学生
    bool addStudent(const Student &student);

    // 根据学号删除学生
    bool removeStudent(const QString &id);

    // 修改学生信息（按学号）
    bool updateStudent(const QString &id, const Student &newStudent);

    // 根据学号查找学生
    Student findStudent(const QString &id) const;

    // 获取所有学生列表
    QList<Student> getAllStudents() const;

    // 从文件加载数据
    bool loadFromFile(const QString &filename);

    // 保存到文件
    bool saveToFile(const QString &filename) const;

private:
    QList<Student> m_students; // 内存中的学生列表
};

#endif // STUDENTMANAGER_H
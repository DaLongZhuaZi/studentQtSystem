// Student.h
// 学生类定义：封装学生的基本信息

#ifndef STUDENT_H
#define STUDENT_H

#include <QString>

class Student
{
public:
    // 构造函数
    Student();
    Student(const QString &id, const QString &name, int age, const QString &major);

    // Getter 方法
    QString getId() const;
    QString getName() const;
    int getAge() const;
    QString getMajor() const;

    // Setter 方法
    void setId(const QString &id);
    void setName(const QString &name);
    void setAge(int age);
    void setMajor(const QString &major);

private:
    QString m_id;      // 学号
    QString m_name;    // 姓名
    int m_age;         // 年龄
    QString m_major;   // 专业
};

#endif // STUDENT_H
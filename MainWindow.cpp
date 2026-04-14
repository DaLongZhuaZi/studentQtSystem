// MainWindow.cpp
// 主窗口实现

#include "MainWindow.h"
#include <QHeaderView>
#include <QIntValidator>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi();
    refreshTable();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUi()
{
    // 设置窗口标题
    setWindowTitle("学生管理系统 - 范本");

    // 创建控件
    m_tableWidget = new QTableWidget(this);
    m_tableWidget->setColumnCount(4);
    m_tableWidget->setHorizontalHeaderLabels({"学号", "姓名", "年龄", "专业"});
    m_tableWidget->horizontalHeader()->setStretchLastSection(true);
    m_tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);

    m_idEdit = new QLineEdit(this);
    m_nameEdit = new QLineEdit(this);
    m_ageEdit = new QLineEdit(this);
    m_ageEdit->setValidator(new QIntValidator(10, 50, this)); // 年龄限制
    m_majorEdit = new QLineEdit(this);

    m_addButton = new QPushButton("添加", this);
    m_deleteButton = new QPushButton("删除", this);
    m_updateButton = new QPushButton("修改", this);
    m_loadButton = new QPushButton("加载", this);
    m_saveButton = new QPushButton("保存", this);

    // 布局
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    QGridLayout *formLayout = new QGridLayout();
    formLayout->addWidget(new QLabel("学号:"), 0, 0);
    formLayout->addWidget(m_idEdit, 0, 1);
    formLayout->addWidget(new QLabel("姓名:"), 0, 2);
    formLayout->addWidget(m_nameEdit, 0, 3);
    formLayout->addWidget(new QLabel("年龄:"), 1, 0);
    formLayout->addWidget(m_ageEdit, 1, 1);
    formLayout->addWidget(new QLabel("专业:"), 1, 2);
    formLayout->addWidget(m_majorEdit, 1, 3);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(m_addButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addWidget(m_updateButton);
    buttonLayout->addWidget(m_loadButton);
    buttonLayout->addWidget(m_saveButton);

    mainLayout->addLayout(formLayout);
    mainLayout->addWidget(m_tableWidget);
    mainLayout->addLayout(buttonLayout);

    // 连接信号槽
    connect(m_addButton, &QPushButton::clicked, this, &MainWindow::onAddButtonClicked);
    connect(m_deleteButton, &QPushButton::clicked, this, &MainWindow::onDeleteButtonClicked);
    connect(m_updateButton, &QPushButton::clicked, this, &MainWindow::onUpdateButtonClicked);
    connect(m_loadButton, &QPushButton::clicked, this, &MainWindow::onLoadButtonClicked);
    connect(m_saveButton, &QPushButton::clicked, this, &MainWindow::onSaveButtonClicked);
    connect(m_tableWidget, &QTableWidget::cellClicked, this, &MainWindow::onTableItemClicked);
}

void MainWindow::refreshTable()
{
    m_tableWidget->clearContents();
    auto students = m_manager.getAllStudents();
    m_tableWidget->setRowCount(students.size());

    for (int i = 0; i < students.size(); ++i) {
        const Student &s = students[i];
        m_tableWidget->setItem(i, 0, new QTableWidgetItem(s.getId()));
        m_tableWidget->setItem(i, 1, new QTableWidgetItem(s.getName()));
        m_tableWidget->setItem(i, 2, new QTableWidgetItem(QString::number(s.getAge())));
        m_tableWidget->setItem(i, 3, new QTableWidgetItem(s.getMajor()));
    }
}

void MainWindow::onAddButtonClicked()
{
    QString id = m_idEdit->text().trimmed();
    QString name = m_nameEdit->text().trimmed();
    int age = m_ageEdit->text().toInt();
    QString major = m_majorEdit->text().trimmed();

    if (id.isEmpty() || name.isEmpty() || major.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "请填写完整信息！");
        return;
    }

    Student student(id, name, age, major);
    if (m_manager.addStudent(student)) {
        refreshTable();
        QMessageBox::information(this, "成功", "学生添加成功！");
        m_idEdit->clear();
        m_nameEdit->clear();
        m_ageEdit->clear();
        m_majorEdit->clear();
    } else {
        QMessageBox::warning(this, "失败", "学号已存在，添加失败！");
    }
}

void MainWindow::onDeleteButtonClicked()
{
    QString id = m_idEdit->text().trimmed();
    if (id.isEmpty()) {
        QMessageBox::warning(this, "错误", "请输入要删除的学号！");
        return;
    }

    if (m_manager.removeStudent(id)) {
        refreshTable();
        QMessageBox::information(this, "成功", "学生删除成功！");
    } else {
        QMessageBox::warning(this, "失败", "未找到该学号的学生！");
    }
}

void MainWindow::onUpdateButtonClicked()
{
    QString id = m_idEdit->text().trimmed();
    QString name = m_nameEdit->text().trimmed();
    int age = m_ageEdit->text().toInt();
    QString major = m_majorEdit->text().trimmed();

    if (id.isEmpty() || name.isEmpty() || major.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "请填写完整信息！");
        return;
    }

    Student newStudent(id, name, age, major);
    if (m_manager.updateStudent(id, newStudent)) {
        refreshTable();
        QMessageBox::information(this, "成功", "学生信息更新成功！");
    } else {
        QMessageBox::warning(this, "失败", "未找到该学号的学生！");
    }
}

void MainWindow::onLoadButtonClicked()
{
    if (m_manager.loadFromFile("students.txt")) {
        refreshTable();
        QMessageBox::information(this, "成功", "数据加载成功！");
    } else {
        QMessageBox::warning(this, "失败", "无法加载 students.txt 文件！");
    }
}

void MainWindow::onSaveButtonClicked()
{
    if (m_manager.saveToFile("students.txt")) {
        QMessageBox::information(this, "成功", "数据已保存到 students.txt！");
    } else {
        QMessageBox::warning(this, "失败", "无法保存到文件！");
    }
}

void MainWindow::onTableItemClicked(int row, int /*column*/)
{
    // 点击表格行时，自动填充编辑框
    m_idEdit->setText(m_tableWidget->item(row, 0)->text());
    m_nameEdit->setText(m_tableWidget->item(row, 1)->text());
    m_ageEdit->setText(m_tableWidget->item(row, 2)->text());
    m_majorEdit->setText(m_tableWidget->item(row, 3)->text());
}
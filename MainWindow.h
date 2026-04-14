// MainWindow.h
// 主窗口类声明

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "StudentManager.h"
#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddButtonClicked();
    void onDeleteButtonClicked();
    void onUpdateButtonClicked();
    void onLoadButtonClicked();
    void onSaveButtonClicked();
    void onTableItemClicked(int row, int column);

private:
    void setupUi();
    void refreshTable();

    StudentManager m_manager;
    QTableWidget *m_tableWidget;
    QLineEdit *m_idEdit;
    QLineEdit *m_nameEdit;
    QLineEdit *m_ageEdit;
    QLineEdit *m_majorEdit;
    QPushButton *m_addButton;
    QPushButton *m_deleteButton;
    QPushButton *m_updateButton;
    QPushButton *m_loadButton;
    QPushButton *m_saveButton;
};

#endif // MAINWINDOW_H
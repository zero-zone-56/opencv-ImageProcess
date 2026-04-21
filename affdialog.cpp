#include "affdialog.h"
#include "ui_affdialog.h"

/**
 * @brief affDialog构造函数
 * @param parent 父窗口指针
 * 初始化affDialog对象，设置UI界面
 */
affDialog::affDialog(QWidget *parent) : QDialog(parent),
                                        ui(new Ui::affDialog)
{
    // 调用UI设置函数，初始化对话框界面
    ui->setupUi(this);
}

/**
 * @brief affDialog析构函数
 * 释放UI资源
 */
affDialog::~affDialog()
{
    // 释放UI对象内存
    delete ui;
}

/**
 * @brief 当用户点击对话框的"确定"按钮时调用
 * 从界面获取变换参数并关闭对话框
 */
void affDialog::on_buttonBox_accepted()
{
    // 从lineEdit获取旋转角度值
    degree = ui->lineEdit->text().toDouble();
    // 从lineEdit_2获取X轴平移值
    tx = ui->lineEdit_2->text().toDouble();
    // 从lineEdit_3获取Y轴平移值
    ty = ui->lineEdit_3->text().toDouble();
    // 从lineEdit_4获取缩放比例
    size = ui->lineEdit_4->text().toDouble();
    // 从lineEdit_5获取剪切参数
    shear = ui->lineEdit_5->text().toDouble();

    // 关闭对话框
    this->close();
}

/**
 * @brief 当用户点击对话框的"取消"按钮时调用
 * 重置变换参数为默认值并关闭对话框
 */
void affDialog::on_buttonBox_rejected()
{
    // 重置旋转角度为0
    degree = 0;
    // 重置X轴平移为0
    tx = 0;
    // 重置Y轴平移为0
    ty = 0;
    // 重置缩放比例为1（原始大小）
    size = 1;
    // 重置剪切参数为0
    shear = 0;

    // 关闭对话框
    this->close();
}

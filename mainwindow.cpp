#include "mainwindow.h"
#include "ui_mainwindow.h"

Mat image[100];
int step = 0;

Mat glasses;
int pers_triger = 0;

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    ui->setupUi(this);
    this->setWindowTitle(tr("Tools"));

    ui->brightness_slider->setMinimum(-20);
    ui->brightness_slider->setMaximum(20);
    ui->contrast_slider->setMinimum(-20);
    ui->contrast_slider->setMaximum(20);
    ui->brightness_slider->setValue(0);
    ui->contrast_slider->setValue(0);

    myTimer = new QTimer(this); // QT 考虑同步
    myTimer->start(500);        // 1秒间隔计时器(500ms)
    connect(myTimer, SIGNAL(timeout()), this, SLOT(un_redo()));
}

MainWindow::~MainWindow()
{
    QMessageBox message(QMessageBox::NoIcon, "Save", "Is it save?", QMessageBox::Yes | QMessageBox::No, NULL);
    if (message.exec() == QMessageBox::Yes)
    {
        if (!image[step].empty())
        {
            QString Simgpath = QFileDialog::getSaveFileName(this, tr("Save File"), "/", tr("PNG(*.png);;JPG(*.jpg)"));
            if (!Simgpath.isNull())
            {
                // OpenCV函数：将图像写入文件
                // 参数1：文件路径，参数2：要保存的图像
                imwrite(Simgpath.toStdString(), image[step]);
            }
        }
    }
    for (int i = 0; i < 100; i++)
    {
        image[i].release();
    }
    delete ui;
}
// qt 显示在屏幕上的函数
void MainWindow::photo_window_update(Mat frame, int r)
{
    static photo_frame P_frame;
    P_frame.frame_update(frame);
    P_frame.show(); // show方法后面的代码会继续执行
    if (r == 1)
    {
        P_frame.frame_load(frame);
    }
    else if (r == 0)
    {
        P_frame.frame_update(frame);
    }
}

// undu redu
void MainWindow::un_redo()
{
    if (image[step].empty())
    {
        ui->blur_btn->setEnabled(false);
        ui->brightness_slider->setEnabled(false);
        ui->contrast_slider->setEnabled(false);
        ui->affin_btn->setEnabled(false);
        ui->perspec_btn->setEnabled(false);
        ui->set_bright_btn->setEnabled(false);
        ui->set_con_btn->setEnabled(false);
        ui->sharpen_btn->setEnabled(false);
        ui->edge_btn->setEnabled(false);
        ui->gray_btn->setEnabled(false);
        ui->close_btn->setEnabled(false);
        ui->open_btn->setEnabled(false);
        ui->dilat_btn->setEnabled(false);
        ui->eros_btn->setEnabled(false);
        ui->draw_btn->setEnabled(false);
        ui->stret_btn->setEnabled(false);
        ui->equal_btn->setEnabled(false);
        ui->normal_btn->setEnabled(false);
    }
    else
    {
        ui->blur_btn->setEnabled(true);
        ui->brightness_slider->setEnabled(true);
        ui->contrast_slider->setEnabled(true);
        ui->affin_btn->setEnabled(true);
        ui->perspec_btn->setEnabled(true);
        ui->set_bright_btn->setEnabled(true);
        ui->set_con_btn->setEnabled(true);
        ui->sharpen_btn->setEnabled(true);
        ui->edge_btn->setEnabled(true);
        ui->gray_btn->setEnabled(true);
        ui->close_btn->setEnabled(true);
        ui->open_btn->setEnabled(true);
        ui->dilat_btn->setEnabled(true);
        ui->eros_btn->setEnabled(true);
        ui->draw_btn->setEnabled(true);
        ui->stret_btn->setEnabled(true);
        ui->equal_btn->setEnabled(true);
        ui->normal_btn->setEnabled(true);
    }
    if (step > 0)
        ui->actionUndo->setEnabled(true);
    else
        ui->actionUndo->setEnabled(false);

    if (!image[step + 1].empty())
        ui->actionRedo->setEnabled(true);
    else
        ui->actionRedo->setEnabled(false);
    ui->label->setText("Step: " + QString::number(step));
}

void MainWindow::on_actionOpen_File_triggered()
{
    QString curPath = QCoreApplication::applicationDirPath();
    QString imgfile = QFileDialog::getOpenFileName(this, tr("Select an Image"), curPath, "Images(*.png *.bmp *.jpg)");
    if (!imgfile.isNull())
    {
        for (int i = 0; i < 100; i++)
        {
            // OpenCV函数：释放图像内存
            image[i].release();
        }
        // OpenCV函数：从文件读取图像
        // 参数：文件路径
        image[0] = imread(imgfile.toStdString());
        step = 0;
        photo_window_update(image[step], 1);
        un_redo();
    }
}

void MainWindow::on_actionUndo_triggered()
{
    step--;
    un_redo();
    photo_window_update(image[step], 0);
}
void MainWindow::on_actionRedo_triggered()
{
    step++;
    un_redo();
    photo_window_update(image[step], 0);
}

void MainWindow::on_actionSave_File_triggered()
{
    if (image[step].empty())
    {
        QMessageBox msgBox;
        msgBox.setText("No flie loaded");
        msgBox.exec();
    }
    else
    {
        QString curPath = QCoreApplication::applicationDirPath();
        QString Simgpath = QFileDialog::getSaveFileName(this, tr("Save File"), curPath, tr("PNG(*.png);;JPG(*.jpg)"));
        if (!Simgpath.isNull())
        {
            imwrite(Simgpath.toStdString(), image[step]);
        }
    }
}

// blur
void MainWindow::on_blur_btn_clicked()
{
    // OpenCV函数：高斯模糊
    // 参数1：输入图像，参数2：输出图像，参数3：卷积核大小，参数4-5：X和Y方向的sigma值
    GaussianBlur(image[step], image[step + 1], Size(9, 9), 0, 0);
    step++;

    photo_window_update(image[step], 0);
    un_redo();
}

void MainWindow::on_sharpen_btn_clicked()
{
    // 创建一个3x3的锐化卷积核
    Mat kernel = (Mat_<float>(3, 3) << 0, -1, 0, -1, 5, -1, 0, -1, 0);
    // OpenCV函数：对图像进行卷积操作
    // 参数1：输入图像，参数2：输出图像，参数3：输出图像深度，参数4：卷积核
    filter2D(image[step], image[step + 1], image[step].depth(), kernel);
    step++;
    photo_window_update(image[step], 0);
    un_redo();
}

void MainWindow::on_contrast_slider_sliderReleased()
{
    // contrast 对比
    int value = ui->contrast_slider->value();
    double alpha = double(value + 10) / 10;
    int beta = 0; // 测试结果
    Mat preview;
    // OpenCV函数：图像类型转换，同时调整亮度和对比度
    // 参数1：输出图像，参数2：输出图像类型（-1表示与输入相同），参数3：对比度因子，参数4：亮度偏移值
    image[step].convertTo(preview, -1, alpha, beta);
    photo_window_update(preview, 0);
    un_redo();
}

void MainWindow::on_brightness_slider_sliderReleased()
{
    int value = ui->brightness_slider->value();
    double alpha = 1;
    int beta = value * 10;
    Mat preview;
    // OpenCV函数：图像类型转换，同时调整亮度和对比度
    // 参数1：输出图像，参数2：输出图像类型（-1表示与输入相同），参数3：对比度因子，参数4：亮度偏移值
    image[step].convertTo(preview, -1, alpha, beta);
    photo_window_update(preview, 0);
    un_redo();
}

void MainWindow::on_set_bright_btn_clicked()
{
    ui->brightness_slider->setValue(0);
    int value = ui->brightness_slider->value();
    double alpha = 1;
    int beta = value * 10;
    // OpenCV函数：图像类型转换，同时调整亮度和对比度
    // 参数1：输出图像，参数2：输出图像类型（-1表示与输入相同），参数3：对比度因子，参数4：亮度偏移值
    image[step].convertTo(image[step + 1], -1, alpha, beta);
    step++;
    photo_window_update(image[step], 0);
    ui->brightness_slider->setValue(0);
}

void MainWindow::on_set_con_btn_clicked()
{
    ui->contrast_slider->setValue(0);
    int value = ui->contrast_slider->value();
    double alpha = double(value + 10) / 10;
    int beta = 0;
    // OpenCV函数：图像类型转换，同时调整亮度和对比度
    // 参数1：输出图像，参数2：输出图像类型（-1表示与输入相同），参数3：对比度因子，参数4：亮度偏移值
    image[step].convertTo(image[step + 1], -1, alpha, beta);
    step++;
    photo_window_update(image[step], 0);
    ui->contrast_slider->setValue(0);
}

// overlay 叠加
void MainWindow::overlayImage(const Mat &background, const Mat &foreground, Mat &output, Point2i location)
{
    background.copyTo(output);
    // 位置表示的行号非负，否则至少从0开始。
    for (int y = std::max(location.y, 0); y < background.rows; ++y)
    {
        int fY = y - location.y;

        if (fY >= foreground.rows)
        {
            break;
        }

        for (int x = std::max(location.x, 0); x < background.cols; ++x)
        {
            int fX = x - location.x;

            if (fX >= foreground.cols)
            {
                break;
            }

            double opacity =
                ((double)foreground.data[fY * foreground.step + fX * foreground.channels() + 3]) / 255.;

            for (int c = 0; opacity > 0 && c < output.channels(); ++c)
            {
                unsigned char foregroundPx =
                    foreground.data[fY * foreground.step + fX * foreground.channels() + c];
                unsigned char backgroundPx =
                    background.data[y * background.step + x * background.channels() + c];
                output.data[y * output.step + output.channels() * x + c] =
                    backgroundPx * (1. - opacity) + foregroundPx * opacity;
            }
        }
    }
}

void MainWindow::on_gray_btn_clicked()
{

    if (image[step].channels() != 1)
    {
        // OpenCV函数：颜色空间转换
        // 参数1：输入图像，参数2：输出图像，参数3：转换类型（BGR转灰度），参数4：输出通道数
        cvtColor(image[step], image[step + 1], COLOR_BGR2GRAY, 1);
        step++;
    }

    photo_window_update(image[step], 0);
    un_redo();
}

void MainWindow::on_edge_btn_clicked()
{
    Mat grad_x, grad_y;
    Mat abs_grad_x, abs_grad_y;

    // OpenCV函数：Sobel边缘检测（X方向）
    // 参数1：输入图像，参数2：输出图像，参数3：输出图像深度，参数4-5：X和Y方向的导数阶数
    // 参数6：卷积核大小，参数7：比例因子，参数8：偏移值，参数9：边界处理方式
    Sobel(image[step], grad_x, CV_16S, 1, 0, 3, 1, 1, BORDER_DEFAULT);
    // OpenCV函数：将16位有符号整数转换为8位无符号整数
    // 参数1：输入图像，参数2：输出图像
    convertScaleAbs(grad_x, abs_grad_x);

    // OpenCV函数：Sobel边缘检测（Y方向）
    Sobel(image[step], grad_y, CV_16S, 0, 1, 3, 1, 1, BORDER_DEFAULT);
    // OpenCV函数：将16位有符号整数转换为8位无符号整数
    convertScaleAbs(grad_y, abs_grad_y);

    // OpenCV函数：图像加权融合
    // 参数1：第一个输入图像，参数2：第一个图像的权重，参数3：第二个输入图像
    // 参数4：第二个图像的权重，参数5：偏移值，参数6：输出图像
    addWeighted(abs_grad_x, 0.5, abs_grad_y, 0.5, 0, image[step + 1]);
    step++;

    photo_window_update(image[step], 0);
    un_redo();
}

void MainWindow::on_eros_btn_clicked()
{
    Mat th_img;

    // OpenCV函数：二值化处理
    // 参数1：输入图像，参数2：输出图像，参数3：阈值，参数4：最大值，参数5：阈值类型
    threshold(image[step], th_img, 128, 255, THRESH_BINARY);
    uchar data[] = {0, 1, 0,
                    1, 1, 1,
                    0, 1, 0};
    Mat mask(3, 3, CV_8UC1, data);

    // OpenCV函数：形态学操作（腐蚀）
    // 参数1：输入图像，参数2：输出图像，参数3：操作类型，参数4：结构元素
    morphologyEx(th_img, image[step + 1], MORPH_ERODE, mask);
    step++;

    photo_window_update(image[step], 0);
    un_redo();
}

void MainWindow::on_dilat_btn_clicked()
{
    Mat th_img;

    // OpenCV函数：二值化处理
    // 参数1：输入图像，参数2：输出图像，参数3：阈值，参数4：最大值，参数5：阈值类型
    threshold(image[step], th_img, 128, 255, THRESH_BINARY);
    uchar data[] = {0, 1, 0,
                    1, 1, 1,
                    0, 1, 1};
    Mat mask(3, 3, CV_8UC1, data);
    // OpenCV函数：形态学操作（膨胀）
    // 参数1：输入图像，参数2：输出图像，参数3：操作类型，参数4：结构元素
    morphologyEx(th_img, image[step + 1], MORPH_DILATE, mask);
    step++;

    photo_window_update(image[step], 0);
    un_redo();
}

void MainWindow::on_open_btn_clicked()
{
    Mat th_img;

    // OpenCV函数：二值化处理
    // 参数1：输入图像，参数2：输出图像，参数3：阈值，参数4：最大值，参数5：阈值类型
    threshold(image[step], th_img, 128, 255, THRESH_BINARY);
    uchar data[] = {0, 1, 0,
                    1, 1, 1,
                    0, 1, 0};
    Mat mask(3, 3, CV_8UC1, data);
    // OpenCV函数：形态学操作（开运算）
    // 参数1：输入图像，参数2：输出图像，参数3：操作类型，参数4：结构元素
    morphologyEx(th_img, image[step + 1], MORPH_OPEN, mask);
    step++;

    photo_window_update(image[step], 0);
    un_redo();
}

void MainWindow::on_close_btn_clicked()
{
    Mat th_img;

    // OpenCV函数：二值化处理
    // 参数1：输入图像，参数2：输出图像，参数3：阈值，参数4：最大值，参数5：阈值类型
    threshold(image[step], th_img, 128, 255, THRESH_BINARY);
    uchar data[] = {0, 1, 0,
                    1, 1, 1,
                    0, 1, 0};
    Mat mask(3, 3, CV_8UC1, data);
    // OpenCV函数：形态学操作（闭运算）
    // 参数1：输入图像，参数2：输出图像，参数3：操作类型，参数4：结构元素
    morphologyEx(th_img, image[step + 1], MORPH_CLOSE, mask);
    step++;
    // update
    photo_window_update(image[step], 0);
    un_redo();
}

// normalize (128-255)
void MainWindow::on_normal_btn_clicked()
{
    // 归一化 = 统一像素范围，让图像亮度 / 数值稳定
    // 把图像像素值缩放到你指定的范围里
    // OpenCV函数：图像归一化
    // 参数1：输入图像，参数2：输出图像，参数3-4：目标范围的最小值和最大值，参数5：归一化类型
    normalize(image[step], image[step + 1], 128, 255, NORM_MINMAX);

    step++;

    // update
    photo_window_update(image[step], 0);
    un_redo();
}

void MainWindow::on_equal_btn_clicked()
{
    if (image[step].channels() == 1)
    {
        // OpenCV函数：直方图均衡化
        // 参数1：输入图像（灰度图），参数2：输出图像
        equalizeHist(image[step], image[step + 1]);
        step++;
    }
    else
    {

        QMessageBox::about(NULL, "Attention", "YOU should change to gray image.");
    }
    photo_window_update(image[step], 0);
    un_redo();
}

// 下面的代码的内容:图像直方图绘制 + 对比度拉伸（自动色阶）
// 这段代码实现两个核心功能：
// 绘制直方图：黑白图显示灰度直方图，彩色图显示 HSV 颜色直方图
// 对比度拉伸：自动找到图像最暗和最亮的像素，把对比度拉满到 0~255（让图像更清晰）

// 用户在界面上点两个按钮，分别触发：
// on_draw_btn_clicked() → 画直方图
// on_stret_btn_clicked() → 对比度拉伸
// 所有功能都依赖下面 3 个工具函数：
// calc_Histo()：计算直方图（核心计算）
// draw_histo() / draw_histo_hue()：画直方图
// search_valueIdx()：找有效像素的最小 / 最大值（对比度拉伸用）
int MainWindow::search_valueIdx(Mat hist, int bias = 0)
{
    for (int i = 0; i < hist.rows; i++)
    {
        int idx = abs(bias - i);
        if (hist.at<float>(idx) > 0)
            return idx; // 검색위치반환
    }
    return -1;
}

void MainWindow::on_stret_btn_clicked()
{
    Mat hist, hist_dst;
    int histsize = 64, ranges = 256;
    calc_Histo(image[step], hist, histsize, ranges);
    float bin_width = (float)ranges / histsize;
    int low_value = (int)(search_valueIdx(hist, 0) * bin_width);
    int high_value = (int)(search_valueIdx(hist, hist.rows - 1) * bin_width);

    int d_value = high_value - low_value;
    image[step + 1] = (image[step] - low_value) * (255.0 / d_value);

    step++;

    photo_window_update(image[step], 0);
    un_redo();
}

void MainWindow::on_draw_btn_clicked()
{

    Mat hist, hist_img, hue_hist, hue_hist_img;
    Mat HSV_img, HSV_arr[3];

    if (image[step].channels() == 1)
    {
        calc_Histo(image[step], hist, 256, 256);
        draw_histo(hist, hist_img, Size(256, 200));

        // OpenCV函数：显示图像
        // 参数1：窗口名称，参数2：要显示的图像
        imshow("his_img", hist_img);
    }
    else
    {
        // OpenCV函数：颜色空间转换
        // 参数1：输入图像，参数2：输出图像，参数3：转换类型（BGR转HSV）
        cvtColor(image[step], HSV_img, COLOR_BGR2HSV);
        // OpenCV函数：分离图像通道
        // 参数1：输入多通道图像，参数2：输出单通道图像数组
        split(HSV_img, HSV_arr);
        calc_Histo(HSV_arr[0], hue_hist, 18, 180);
        draw_histo_hue(hue_hist, hue_hist_img, Size(360, 200));

        // OpenCV函数：显示图像
        // 参数1：窗口名称，参数2：要显示的图像
        imshow("hue_his_img", hue_hist_img);
    }

    photo_window_update(image[step], 0);
    un_redo();
}

void MainWindow::calc_Histo(const Mat &image, Mat &hist, int bins, int range_max = 256)
{
    int histSize[] = {bins};               // 直方图柱子数量
    float range[] = {0, (float)range_max}; // 像素值范围 0~255
    int channels[] = {0};                  // 使用第0个通道（灰度/色相）
    const float *ranges[] = {range};

    // OpenCV函数：计算直方图
    // 参数1：输入图像数组，参数2：图像数量，参数3：通道索引数组
    // 参数4：掩码图像，参数5：输出直方图，参数6：直方图维度
    // 参数7：每个维度的直方图大小，参数8：每个维度的值范围
    calcHist(&image, 1, channels, Mat(), hist, 1, histSize, ranges);
}

void MainWindow::draw_histo(Mat hist, Mat &hist_img, Size size = Size(256, 200))
{
    hist_img = Mat(size, CV_8U, Scalar(255));     // 白色画布
    float bin = (float)hist_img.cols / hist.rows; // 每个柱子宽度
    // OpenCV函数：图像归一化
    // 参数1：输入图像，参数2：输出图像，参数3-4：目标范围的最小值和最大值，参数5：归一化类型
    normalize(hist, hist, 0, hist_img.rows, NORM_MINMAX); // 归一化高度,像素一般都是有几万个以上的，但是要画在高只有200pixel的画布上(hist_img.rows),所以就必须进行归一化

    for (int i = 0; i < hist.rows; i++)
    {
        float start_x = i * bin;
        float end_x = (i + 1) * bin;
        Point2f pt1(start_x, 0);
        Point2f pt2(end_x, hist.at<float>(i)); // hist.at<float>(i) 就是柱子高度

        if (pt2.y > 0)
            rectangle(hist_img, pt1, pt2, Scalar(0), -1);
    }
    flip(hist_img, hist_img, 0); // 上下翻转（让柱子从下往上长）
}

Mat MainWindow::make_palatte(int rows)
{
    Mat hsv(rows, 1, CV_8UC3);
    for (int i = 0; i < rows; i++)
    {
        uchar hue = saturate_cast<uchar>((float)i / rows * 180);
        hsv.at<Vec3b>(i) = Vec3b(hue, 255, 255);
    }
    cvtColor(hsv, hsv, COLOR_HSV2BGR);
    return hsv;
}

void MainWindow::draw_histo_hue(Mat hist, Mat &hist_img, Size size = Size(256, 200))
{
    Mat hsv_palatte = make_palatte(hist.rows);

    hist_img = Mat(size, CV_8UC3, Scalar(255, 255, 255));
    float bin = (float)hist_img.cols / hist.rows;
    // OpenCV函数：图像归一化
    // 参数1：输入图像，参数2：输出图像，参数3-4：目标范围的最小值和最大值，参数5：归一化类型
    normalize(hist, hist, 0, hist_img.rows, NORM_MINMAX);
    for (int i = 0; i < hist.rows; i++)
    {
        float start_x = i * bin;
        float end_x = (i + 1) * bin;
        Point2f pt1(start_x, 0);
        Point2f pt2(end_x, hist.at<float>(i));

        Scalar color = hsv_palatte.at<Vec3b>(i);
        if (pt2.y > 0)
            rectangle(hist_img, pt1, pt2, color, -1);
    }
    flip(hist_img, hist_img, 0);
}

void MainWindow::on_affin_btn_clicked()
{
    Point2f center(image[step].cols / 2, image[step].rows / 2);

    affDialog *myaff = new affDialog(this);
    myaff->exec();

    // OpenCV函数：获取旋转矩阵
    // 参数1：旋转中心，参数2：旋转角度，参数3：缩放因子
    Mat m1 = getRotationMatrix2D(center, myaff->degree, 1);
    Matx13d mat_add(0, 0, 1);
    m1.push_back((Mat)mat_add);

    Matx33d m2(1, 0, myaff->tx, 0, 1, myaff->ty, 0, 0, 0);
    // resize
    Matx33d m3(myaff->size, 0, 0, 0, myaff->size, 0, 0, 0, 0);
    // shear
    Matx33d m4(1, myaff->shear, 0, 0, 1, 0, 0, 0, 0);
    delete myaff;
    // resize
    Mat m = (Mat)m4 * m3 * m2 * m1;
    m.pop_back();

    // OpenCV函数：仿射变换
    // 参数1：输入图像，参数2：输出图像，参数3：变换矩阵，参数4：输出图像大小
    warpAffine(image[step], image[step + 1], m, Size(image[step].cols, image[step].rows));

    step++;

    photo_window_update(image[step], 0);
    un_redo();
}

void MainWindow::on_perspec_btn_clicked()
{
    pers_triger = 1;
}
void MainWindow::on_actionSharpen_triggered()
{
    on_sharpen_btn_clicked();
}
void MainWindow::on_actionBlur_triggered()
{
    on_blur_btn_clicked();
}
void MainWindow::on_actionGray_level_triggered()
{
    on_gray_btn_clicked();
}
void MainWindow::on_actionEdge_detection_triggered()
{
    on_edge_btn_clicked();
}
void MainWindow::on_actionAffine_Rotation_triggered()
{
    on_affin_btn_clicked();
}
void MainWindow::on_actionPerspective_Transform_triggered()
{
    on_perspec_btn_clicked();
}
void MainWindow::on_actionErosion_triggered()
{
    on_eros_btn_clicked();
}
void MainWindow::on_actionDilation_triggered()
{
    on_dilat_btn_clicked();
}
void MainWindow::on_actionOpen_triggered()
{
    on_open_btn_clicked();
}
void MainWindow::on_actionClose_triggered()
{
    on_close_btn_clicked();
}
void MainWindow::on_actionNormalize_triggered()
{
    on_normal_btn_clicked();
}
void MainWindow::on_actionEqualize_triggered()
{
    on_equal_btn_clicked();
}
void MainWindow::on_actionStretching_triggered()
{
    on_stret_btn_clicked();
}
void MainWindow::on_actionDraw_Histogram_triggered()
{
    on_draw_btn_clicked();
}

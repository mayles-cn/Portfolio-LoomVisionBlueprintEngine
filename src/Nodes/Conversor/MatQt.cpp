#include "MatQt.h"
#include <QDebug>
QImage MatToQImage(const cv::Mat& mat) {
    switch (mat.type()) {
        // 8-bit, 4 channel
        case CV_8UC4: {
            const QImage image(mat.data, mat.cols, mat.rows, mat.step, QImage::Format_ARGB32);
            return image.copy();
        }

        // 8-bit, 3 channel
        case CV_8UC3: {
            const QImage image(mat.data, mat.cols, mat.rows, mat.step, QImage::Format_RGB888);
            return image.rgbSwapped().copy();
        }

        // 8-bit, 1 channel
        case CV_8UC1: {
            static QVector<QRgb> sColorTable;
            if (sColorTable.isEmpty()) {
                for (int i = 0; i < 256; ++i)
                    sColorTable.push_back(qRgb(i, i, i));
            }
            QImage image(mat.data, mat.cols, mat.rows, mat.step, QImage::Format_Indexed8);
            image.setColorTable(sColorTable);
            return image.copy();
        }

        default:
            qWarning("MatToQImage() - cv::Mat image type not handled in switch:");
            break;
    }

    return QImage();
}


cv::Mat QImageToMat(const QImage& image) {
    if (image.isNull()) {
        return cv::Mat();
    }

    switch (image.format()) {
        case QImage::Format_Grayscale8:
        case QImage::Format_Indexed8: {
            const QImage gray = image.convertToFormat(QImage::Format_Grayscale8);
            cv::Mat mat(gray.height(),
                        gray.width(),
                        CV_8UC1,
                        const_cast<uchar*>(gray.constBits()),
                        gray.bytesPerLine());
            return mat.clone();
        }

        case QImage::Format_RGB888: {
            cv::Mat rgb(image.height(),
                        image.width(),
                        CV_8UC3,
                        const_cast<uchar*>(image.constBits()),
                        image.bytesPerLine());
            cv::Mat bgr;
            cv::cvtColor(rgb, bgr, cv::COLOR_RGB2BGR);
            return bgr;
        }

        case QImage::Format_ARGB32:
        case QImage::Format_ARGB32_Premultiplied:
        case QImage::Format_RGB32:
        default: {
            if (image.format() != QImage::Format_ARGB32
                && image.format() != QImage::Format_ARGB32_Premultiplied
                && image.format() != QImage::Format_RGB32) {
                qWarning() << "QImage format converted to RGB888 in QImageToMat:" << image.format();
            }

            const QImage rgb888 = image.convertToFormat(QImage::Format_RGB888);
            cv::Mat rgb(rgb888.height(),
                        rgb888.width(),
                        CV_8UC3,
                        const_cast<uchar*>(rgb888.constBits()),
                        rgb888.bytesPerLine());
            cv::Mat bgr;
            cv::cvtColor(rgb, bgr, cv::COLOR_RGB2BGR);
            return bgr;
        }
    }
}

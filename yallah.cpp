#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "Hata: Kamera acilamadi.\n";
        return -1;
    }

    cv::CascadeClassifier faceCascade;
    if (!faceCascade.load("haarcascade_frontalface_default.xml")) {
        std::cerr << "Hata: haarcascade_frontalface_default.xml yuklenemedi.\n";
        return -1;
    }

    cv::Mat frame, gray, display;
    std::cout << "Agiz bolgesi kontrolu basladi. Cikmak icin ESC tusuna basin.\n";

    while (true) {
        cap >> frame;
        if (frame.empty()) {
            std::cerr << "Uyari: Bos kare alindi.\n";
            break;
        }

        display = frame.clone();
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        cv::equalizeHist(gray, gray);

        std::vector<cv::Rect> faces;
        faceCascade.detectMultiScale(gray, faces, 1.15, 5, 0, cv::Size(80, 80));

        for (const auto& face : faces) {
            cv::rectangle(display, face, cv::Scalar(0, 255, 0), 2);

            
            int roiX = face.x + static_cast<int>(face.width * 0.22);
            int roiY = face.y + static_cast<int>(face.height * 0.63);
            int roiW = static_cast<int>(face.width * 0.56);
            int roiH = static_cast<int>(face.height * 0.26);

            cv::Rect mouthRoi(roiX, roiY, roiW, roiH);
            mouthRoi &= cv::Rect(0, 0, frame.cols, frame.rows);

            if (mouthRoi.width > 10 && mouthRoi.height > 10) {
                cv::Mat roiColor = display(mouthRoi);
                cv::Mat roiGray;
                cv::cvtColor(roiColor, roiGray, cv::COLOR_BGR2GRAY);

                
                cv::Mat brightMask, blurred, edges;
                cv::GaussianBlur(roiGray, blurred, cv::Size(5, 5), 0);
                cv::threshold(blurred, brightMask, 185, 255, cv::THRESH_BINARY);
                cv::Canny(blurred, edges, 60, 150);

                std::vector<std::vector<cv::Point>> contours;
                cv::findContours(brightMask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

                bool candidateFound = false;
                for (const auto& contour : contours) {
                    double area = cv::contourArea(contour);
                    cv::Rect box = cv::boundingRect(contour);

                    
                    double aspectRatio = (box.height > 0)
                        ? static_cast<double>(box.width) / static_cast<double>(box.height)
                        : 0.0;
                    double invAspect = (box.width > 0)
                        ? static_cast<double>(box.height) / static_cast<double>(box.width)
                        : 0.0;
                    double elongated = std::max(aspectRatio, invAspect);

                    if (area > 45.0 && elongated > 1.8) {
                        candidateFound = true;
                        cv::Rect globalBox(
                            mouthRoi.x + box.x,
                            mouthRoi.y + box.y,
                            box.width,
                            box.height
                        );
                        cv::rectangle(display, globalBox, cv::Scalar(0, 0, 255), 2);
                    }
                }

                cv::Scalar roiColorBox = candidateFound ? cv::Scalar(0, 0, 255) : cv::Scalar(255, 180, 0);
                cv::rectangle(display, mouthRoi, roiColorBox, 2);

                if (candidateFound) {
                    cv::putText(
                        display,
                        "UYARI: Agizda nesne / sigara ihtimali!",
                        cv::Point(std::max(10, face.x), std::max(25, face.y - 12)),
                        cv::FONT_HERSHEY_SIMPLEX,
                        0.65,
                        cv::Scalar(0, 0, 255),
                        2
                    );
                }
            }
        }

        cv::imshow("OpenCV Agiz Bolgesi Takip Prototipi", display);

        if (cv::waitKey(1) == 27) { 
            break;
        }
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
////////////////////////////////////////////////// en super isleyeni websocket olmadan //////////////////////////////////
/*

#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <chrono>
#include <thread>

using namespace std;
using namespace cv;

#define WARMUP_FRAMES 20
#define MIN_CONTOUR_AREA 200
#define THRESHOLD_VALUE 15
#define MAX_CAMERA_PORT 10 // En fazla 10 farklı portu dene (0-9)

/// Otomatik olarak çalışan bir kamera portu bulur
int findAvailableCamera() {
    for (int i = 0; i < MAX_CAMERA_PORT; i++) {
        VideoCapture tempCap(i);
        Mat frame;
        if (tempCap.isOpened()) {
            tempCap >> frame;
            if (!frame.empty()) {
                tempCap.release();
                return i;
            }
        }
    }
    return -1; // Kamera bulunamadı
}

int main() {
    // Kamera portunu otomatik bul
    int cameraPort = findAvailableCamera();
    if (cameraPort == -1) {
        cout << "❌ Uygun kamera bulunamadı! Lütfen bağlı bir kamera olduğundan emin olun.\n";
        return -1;
    }
    cout << "✅ Kamera bulundu: /dev/video" << cameraPort << " (port " << cameraPort << ")\n";

    // Kamera başlatma
    VideoCapture cap(cameraPort);
    if (!cap.isOpened()) {
        cout << "❌ Kamera açılamadı! Port: " << cameraPort << "\n";
        return -1;
    }

    // Kamerayı ısıt
    cout << "📷 Kamera hazırlanıyor...\n";
    for (int i = 0; i < WARMUP_FRAMES; i++) {
        Mat tempFrame;
        cap >> tempFrame;
        if (tempFrame.empty()) {
            cerr << "⚠️ Kamera görüntüsü boş geldi!\n";
            cap.release();
            return -1;
        }
        imshow("📷 Kamera Görüntüsü", tempFrame);
        waitKey(30);
    }

    // İlk görüntü
    Mat frame1, gray1;
    cout << "📷 İlk görüntü için bir tuşa bas...\n";
    while (true) {
        cap >> frame1;
        if (frame1.empty()) {
            cerr << "⚠️ Kamera görüntüsü boş geldi!\n";
            cap.release();
            destroyAllWindows();
            return -1;
        }
        imshow("📷 Kamera (İlk Görüntü)", frame1);
        if (waitKey(30) >= 0) break;
    }
    destroyWindow("📷 Kamera (İlk Görüntü)");

    cvtColor(frame1, gray1, COLOR_BGR2GRAY);
    GaussianBlur(gray1, gray1, Size(5, 5), 0);

    // İkinci görüntü
    Mat frame2, gray2;
    cout << "📷 İkinci görüntü için bir tuşa bas (hareket sonrası)...\n";
    while (true) {
        cap >> frame2;
        if (frame2.empty()) {
            cerr << "⚠️ Görüntü boş geldi!\n";
            cap.release();
            destroyAllWindows();
            return -1;
        }
        imshow("📷 Kamera (İkinci Görüntü)", frame2);
        if (waitKey(30) >= 0) break;
    }
    destroyWindow("📷 Kamera (İkinci Görüntü)");

    cvtColor(frame2, gray2, COLOR_BGR2GRAY);
    GaussianBlur(gray2, gray2, Size(5, 5), 0);

    // Farkı hesapla
    Mat diff, thresh;
    absdiff(gray1, gray2, diff);
    threshold(diff, thresh, THRESHOLD_VALUE, 255, THRESH_BINARY);

    // Gürültü temizliği
    Mat kernel = getStructuringElement(MORPH_ELLIPSE, Size(3, 3));
    dilate(thresh, thresh, kernel, Point(-1, -1), 1);
    erode(thresh, thresh, kernel, Point(-1, -1), 1);

    // Görüntüleri kaydet
    imwrite("fark_goruntusu.jpg", diff);
    imwrite("esiklenmis_goruntu.jpg", thresh);

    // Kontur bul
    vector<vector<Point>> contours;
    findContours(thresh, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    // Dairelerle işaretle ve koordinat yazdır
    Mat result = frame2.clone();
    cout << "ℹ️ Tespit edilen kontur sayısı: " << contours.size() << "\n";
    for (const auto& contour : contours) {
        if (contourArea(contour) < MIN_CONTOUR_AREA) continue;
        Point2f center;
        float radius;
        minEnclosingCircle(contour, center, radius);
        radius *= 0.8;
        circle(result, center, static_cast<int>(radius), Scalar(0, 0, 255), 3);
        circle(result, center, 3, Scalar(255, 255, 255), FILLED); // küçük beyaz nokta

        // Koordinatları yazdır
        cout << "🕳️ Farklı bölge koordinatı: (" << center.x << ", " << center.y << ")\n";
    }

    // Sonucu göster ve kaydet
    imshow("📷 Farklarla İşaretlenmiş Görüntü", result);
    imwrite("farkli_bolgeler.jpg", result);
    imwrite("ilk_goruntu.jpg", frame1);
    imwrite("ikinci_goruntu.jpg", frame2);
    cout << "📸 Farklılıklar ve görüntüler kaydedildi.\n";

    waitKey(0);
    cap.release();
    destroyAllWindows();
    return 0;
}

*/









































































////////////////////////////////// en ideal isleyeni /////////////////////////
/*
#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

using namespace std;
using namespace cv;

#define WARMUP_FRAMES 20
#define MIN_CONTOUR_AREA 200
#define THRESHOLD_VALUE 15
#define MAX_CAMERA_PORT 10

// Otomatik olarak çalışan bir kamera portu bulur
int findAvailableCamera() {
    for (int i = 0; i < MAX_CAMERA_PORT; i++) {
        VideoCapture tempCap(i);
        Mat frame;
        if (tempCap.isOpened()) {
            tempCap >> frame;
            if (!frame.empty()) {
                tempCap.release();
                return i;
            }
        }
    }
    return -1;
}

// DFT ile yüksek frekans filtresi uygula
Mat applyHighPassDFT(const Mat& gray) {
    Mat padded;
    int m = getOptimalDFTSize(gray.rows);
    int n = getOptimalDFTSize(gray.cols);
    copyMakeBorder(gray, padded, 0, m - gray.rows, 0, n - gray.cols, BORDER_CONSTANT, Scalar::all(0));

    Mat planes[] = { Mat_<float>(padded), Mat::zeros(padded.size(), CV_32F) };
    Mat complexI;
    merge(planes, 2, complexI);

    dft(complexI, complexI);

    int cx = complexI.cols / 2;
    int cy = complexI.rows / 2;

    Mat q0(complexI, Rect(0, 0, cx, cy));
    Mat q1(complexI, Rect(cx, 0, cx, cy));
    Mat q2(complexI, Rect(0, cy, cx, cy));
    Mat q3(complexI, Rect(cx, cy, cx, cy));

    Mat tmp;
    q0.copyTo(tmp); q3.copyTo(q0); tmp.copyTo(q3);
    q1.copyTo(tmp); q2.copyTo(q1); tmp.copyTo(q2);

    // Düşük frekansları maskele (merkezi zayıflat)
    Mat mask = Mat::ones(complexI.size(), CV_32F);
    circle(mask, Point(cx, cy), 30, Scalar::all(0), -1);

    split(complexI, planes);
    planes[0] = planes[0].mul(mask);
    planes[1] = planes[1].mul(mask);
    merge(planes, 2, complexI);

    Mat invDFT, restored;
    idft(complexI, invDFT, DFT_SCALE | DFT_REAL_OUTPUT);
    normalize(invDFT, restored, 0, 255, NORM_MINMAX);
    restored.convertTo(restored, CV_8U);

    return restored;
}

int main() {
    int cameraPort = findAvailableCamera();
    if (cameraPort == -1) {
        cout << "❌ Uygun kamera bulunamadı!\n";
        return -1;
    }

    VideoCapture cap(cameraPort);
    if (!cap.isOpened()) {
        cout << "❌ Kamera açılamadı!\n";
        return -1;
    }

    cout << "📷 Kamera hazırlanıyor...\n";
    for (int i = 0; i < WARMUP_FRAMES; i++) {
        Mat temp;
        cap >> temp;
        waitKey(30);
    }

    Mat frame1, gray1;
    cout << "📷 İlk görüntü için bir tuşa bas...\n";
    while (true) {
        cap >> frame1;
        imshow("İlk Görüntü", frame1);
        if (waitKey(30) >= 0) break;
    }
    destroyWindow("İlk Görüntü");

    cvtColor(frame1, gray1, COLOR_BGR2GRAY);
    GaussianBlur(gray1, gray1, Size(5, 5), 0);
    gray1 = applyHighPassDFT(gray1);

    Mat frame2, gray2;
    cout << "📷 İkinci görüntü için bir tuşa bas...\n";
    while (true) {
        cap >> frame2;
        imshow("İkinci Görüntü", frame2);
        if (waitKey(30) >= 0) break;
    }
    destroyWindow("İkinci Görüntü");

    cvtColor(frame2, gray2, COLOR_BGR2GRAY);
    GaussianBlur(gray2, gray2, Size(5, 5), 0);
    gray2 = applyHighPassDFT(gray2);

    Mat diff, thresh;
    absdiff(gray1, gray2, diff);
    threshold(diff, thresh, THRESHOLD_VALUE, 255, THRESH_BINARY);

    Mat kernel = getStructuringElement(MORPH_ELLIPSE, Size(3, 3));
    dilate(thresh, thresh, kernel);
    erode(thresh, thresh, kernel);

    imwrite("dft_diff.jpg", diff);
    imwrite("dft_thresh.jpg", thresh);

    vector<vector<Point>> contours;
    findContours(thresh, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    double maxArea = 0;
    Point2f maxCenter;
    float maxRadius = 0;

    for (const auto& contour : contours) {
        double area = contourArea(contour);
        if (area > MIN_CONTOUR_AREA && area > maxArea) {
            maxArea = area;
            minEnclosingCircle(contour, maxCenter, maxRadius);
        }
    }

    Mat result = frame2.clone();

    if (maxArea > 0) {
        cout << "🎯 Eşiklenmiş farktan alınan koordinat: (" << maxCenter.x << ", " << maxCenter.y << ")\n";
        circle(result, maxCenter, static_cast<int>(maxRadius * 0.8), Scalar(0, 0, 255), 3);
        circle(result, maxCenter, 3, Scalar(255, 255, 255), FILLED);
    } else {
        cout << "⚠️ Belirgin fark bulunamadı.\n";
    }

    imshow("Sonuç", result);
    imshow("Fark", diff);
    imshow("Eşiklenmiş", thresh);
    imwrite("sonuc_daireli.jpg", result);

    waitKey(0);
    cap.release();
    destroyAllWindows();

    return 0;
}

*/






































































/*

// Gerekli kütüphaneler
#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>
#include <nlohmann/json.hpp>
#include <iostream>
#include <vector>
#include <thread>
#include <random>

using websocketpp::connection_hdl;
typedef websocketpp::server<websocketpp::config::asio> server;
using json = nlohmann::json;

std::set<connection_hdl, std::owner_less<connection_hdl>> clients;
server ws_server;

// WebSocket handlers
void on_open(connection_hdl hdl) {
    clients.insert(hdl);
}

void on_close(connection_hdl hdl) {
    clients.erase(hdl);
}

void broadcast(const std::string& message) {
    for (auto& client : clients) {
        try {
            ws_server.send(client, message, websocketpp::frame::opcode::text);
        } catch (const websocketpp::exception& e) {
            std::cerr << "Broadcast error: " << e.what() << std::endl;
        }
    }
}

// Multi-layer neural network
class NeuralNetwork {
private:
    std::vector<double> w_hidden; // Hidden layer weights
    std::vector<double> w_output; // Output layer weights
    double b_hidden, b_output;
    const int hidden_nodes = 8;

public:
    NeuralNetwork() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::normal_distribution<double> dist(0.0, 0.1);

        w_hidden.resize(5 * hidden_nodes);
        w_output.resize(hidden_nodes);
        for (auto& w : w_hidden) w = dist(gen);
        for (auto& w : w_output) w = dist(gen);
        b_hidden = dist(gen);
        b_output = dist(gen);
    }

    double sigmoid(double x) {
        return 1.0 / (1.0 + std::exp(-x));
    }

    bool predict(double intensity_diff, double roundness, double area, double contrast, double prev_mask) {
        std::vector<double> inputs = {intensity_diff, roundness, area, contrast, prev_mask};
        std::vector<double> hidden(hidden_nodes, 0.0);

        for (int i = 0; i < hidden_nodes; ++i) {
            for (int j = 0; j < 5; ++j) {
                hidden[i] += inputs[j] * w_hidden[i * 5 + j];
            }
            hidden[i] = sigmoid(hidden[i] + b_hidden);
        }

        double output = 0.0;
        for (int i = 0; i < hidden_nodes; ++i) {
            output += hidden[i] * w_output[i];
        }
        output = sigmoid(output + b_output);

        return output > 0.18;
    }
};

// Find and validate camera
int find_camera_index() {
    for (int i = 0; i < 10; ++i) {
        // Try v4l2 backend explicitly
        cv::VideoCapture cap(i, cv::CAP_V4L2);
        if (cap.isOpened()) {
            std::cout << "Camera found at index " << i << " (V4L2)" << std::endl;
            return i;
        }
        // Fallback to default backend
        cap = cv::VideoCapture(i);
        if (cap.isOpened()) {
            std::cout << "Camera found at index " << i << " (Default)" << std::endl;
            return i;
        }
    }
    return -1;
}

int main() {
    // Start WebSocket server
    std::thread ws_thread([](){
        ws_server.set_open_handler(on_open);
        ws_server.set_close_handler(on_close);
        ws_server.init_asio();
        ws_server.listen(9000);
        ws_server.start_accept();
        ws_server.run();
    });

    // Find camera
    int cam_index = find_camera_index();
    if (cam_index == -1) {
        std::cerr << "No camera found!" << std::endl;
        return -1;
    }

    // Initialize camera with v4l2 backend
    cv::VideoCapture cap(cam_index, cv::CAP_V4L2);
    if (!cap.isOpened()) {
        // Fallback to default backend
        cap = cv::VideoCapture(cam_index);
        if (!cap.isOpened()) {
            std::cerr << "Failed to open camera at index " << cam_index << std::endl;
            return -1;
        }
    }

    cap.set(cv::CAP_PROP_FRAME_WIDTH, 1280);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 720);
    cap.set(cv::CAP_PROP_FPS, 30);

    cv::Mat reference, frame, gray_ref, gray_cur, diff;
    NeuralNetwork nn;

    // Capture reference frame with validation
    bool ref_captured = false;
    for (int i = 0; i < 10 && !ref_captured; ++i) {
        if (cap.read(reference) && !reference.empty()) {
            cv::cvtColor(reference, gray_ref, cv::COLOR_BGR2GRAY);
            cv::GaussianBlur(gray_ref, gray_ref, cv::Size(5, 5), 0);
            ref_captured = true;
        } else {
            std::cerr << "Failed to capture reference frame, attempt " << i + 1 << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
    if (!ref_captured) {
        std::cerr << "Could not capture valid reference frame!" << std::endl;
        cap.release();
        ws_server.stop();
        ws_thread.join();
        return -1;
    }

    std::vector<cv::Point2f> prev_holes;
    const int max_holes = 100;
    const double min_hole_distance = 05.0;

    while (true) {
        if (!cap.read(frame) || frame.empty()) {
            std::cerr << "Failed to read frame or frame is empty!" << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            continue;
        }

        cv::cvtColor(frame, gray_cur, cv::COLOR_BGR2GRAY);
        cv::GaussianBlur(gray_cur, gray_cur, cv::Size(5, 5), 0);

        cv::Mat binary;
        cv::adaptiveThreshold(gray_cur, binary, 255, cv::ADAPTIVE_THRESH_GAUSSIAN_C,
                            cv::THRESH_BINARY_INV, 11, 2);

        cv::absdiff(gray_ref, gray_cur, diff);
        cv::threshold(diff, diff, 25, 255, cv::THRESH_BINARY);
        cv::medianBlur(diff, diff, 7);

        cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(5, 5));
        cv::morphologyEx(diff, diff, cv::MORPH_OPEN, kernel);
        cv::morphologyEx(diff, diff, cv::MORPH_CLOSE, kernel);

        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(diff.clone(), contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        for (const auto& contour : contours) {
            double area = cv::contourArea(contour);
            if (area < 8 || area > 1000) continue;

            cv::Rect bbox = cv::boundingRect(contour);
            double roundness = 4 * CV_PI * area / (pow(cv::arcLength(contour, true), 2));
            if (roundness < 0.6) continue;

            double intensity_diff = cv::mean(diff(bbox))[0] / 255.0;
            double contrast = std::abs(cv::mean(gray_cur(bbox))[0] - cv::mean(gray_ref(bbox))[0]) / 255.0;
            double prev_mask = 0.0;

            cv::Point2f center(bbox.x + bbox.width / 2.0, bbox.y + bbox.height / 2.0);
            bool is_new = true;
            for (const auto& prev_hole : prev_holes) {
                if (cv::norm(center - prev_hole) < min_hole_distance) {
                    is_new = false;
                    break;
                }
            }

            if (!is_new) continue;

            bool is_hole = nn.predict(intensity_diff, roundness, area / 100.0, contrast, prev_mask);
            if (is_hole) {
                prev_holes.push_back(center);
                if (prev_holes.size() > max_holes) {
                    prev_holes.erase(prev_holes.begin());
                }

                cv::circle(frame, center, 5, cv::Scalar(0, 0, 255), -1);
                json j = {{"x", center.x}, {"y", center.y}, {"area", area}};
                broadcast(j.dump());

                gray_ref = gray_cur.clone();
            }
        }

        cv::imshow("Bullet Hole Detection", frame);
        cv::imshow("Difference", diff);
        cv::imshow("Binary", binary);

        if (cv::waitKey(10) == 27) break;
    }

    cap.release();
    cv::destroyAllWindows();
    ws_server.stop();
    ws_thread.join();
    return 0;
}

*/























































///////////////////////////////////////////////////// yoxlamaq //////////////////////////////////////////////////////
/*
#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>
#include <nlohmann/json.hpp>
#include <iostream>
#include <vector>
#include <thread>
#include <random>
#include <chrono>

using websocketpp::connection_hdl;
typedef websocketpp::server<websocketpp::config::asio> server;
using json = nlohmann::json;

std::set<connection_hdl, std::owner_less<connection_hdl>> clients;
server ws_server;

// WebSocket handlers
void on_open(connection_hdl hdl) {
    clients.insert(hdl);
    std::cout << "New client connected" << std::endl;
}

void on_close(connection_hdl hdl) {
    clients.erase(hdl);
    std::cout << "Client disconnected" << std::endl;
}

void broadcast(const std::string& message) {
    for (auto& client : clients) {
        try {
            ws_server.send(client, message, websocketpp::frame::opcode::text);
        } catch (const websocketpp::exception& e) {
            std::cerr << "Broadcast error: " << e.what() << std::endl;
        }
    }
}

// Multi-layer neural network
class NeuralNetwork {
private:
    std::vector<double> w_hidden;
    std::vector<double> w_output;
    double b_hidden, b_output;
    const int hidden_nodes = 8;

public:
    NeuralNetwork() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::normal_distribution<double> dist(0.0, 0.1);

        w_hidden.resize(4 * hidden_nodes);
        w_output.resize(hidden_nodes);
        for (auto& w : w_hidden) w = dist(gen);
        for (auto& w : w_output) w = dist(gen);
        b_hidden = dist(gen);
        b_output = dist(gen);
    }

    double sigmoid(double x) {
        return 1.0 / (1.0 + std::exp(-x));
    }

    bool predict(double intensity_diff, double roundness, double area, double contrast) {
        std::vector<double> inputs = {intensity_diff, roundness, area, contrast};
        std::vector<double> hidden(hidden_nodes, 0.0);

        for (int i = 0; i < hidden_nodes; ++i) {
            for (int j = 0; j < 4; ++j) {
                hidden[i] += inputs[j] * w_hidden[i * 4 + j];
            }
            hidden[i] = sigmoid(hidden[i] + b_hidden);
        }

        double output = 0.0;
        for (int i = 0; i < hidden_nodes; ++i) {
            output += hidden[i] * w_output[i];
        }
        output = sigmoid(output + b_output);

        return output > 0.15;
    }
};

int find_camera_index() {
    for (int i = 0; i < 10; ++i) {
        cv::VideoCapture cap(i, cv::CAP_V4L2);
        if (cap.isOpened()) {
            std::cout << "Camera found at index " << i << " (V4L2)" << std::endl;
            return i;
        }
        
        cap = cv::VideoCapture(i);
        if (cap.isOpened()) {
            std::cout << "Camera found at index " << i << " (Default)" << std::endl;
            return i;
        }
    }
    return -1;
}

int main() {
    // WebSocket server
    std::thread ws_thread([](){
        try {
            ws_server.set_open_handler(on_open);
            ws_server.set_close_handler(on_close);
            ws_server.init_asio();
            ws_server.listen(9000);
            ws_server.start_accept();
            std::cout << "WebSocket server started on port 9000" << std::endl;
            ws_server.run();
        } catch (const std::exception& e) {
            std::cerr << "WebSocket server error: " << e.what() << std::endl;
        }
    });

    // Camera setup
    int cam_index = find_camera_index();
    if (cam_index == -1) {
        std::cerr << "No camera found!" << std::endl;
        ws_server.stop();
        ws_thread.join();
        return -1;
    }

    cv::VideoCapture cap;
    if (!cap.open(cam_index, cv::CAP_V4L2)) {
        if (!cap.open(cam_index)) {
            std::cerr << "Failed to open camera at index " << cam_index << std::endl;
            ws_server.stop();
            ws_thread.join();
            return -1;
        }
    }

    cap.set(cv::CAP_PROP_FRAME_WIDTH, 1280);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 720);
    cap.set(cv::CAP_PROP_FPS, 30);

    int width = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_WIDTH));
    int height = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_HEIGHT));
    double fps = cap.get(cv::CAP_PROP_FPS);
    std::cout << "Camera resolution: " << width << "x" << height 
              << ", FPS: " << fps << std::endl;

    cv::Mat reference, frame, gray_ref, gray_cur, diff, binary;
    NeuralNetwork nn;

    // Reference frame capture (FIXED)
    bool ref_captured = false;
    for (int i = 0; i < 10; ++i) {
        if (cap.read(reference)) {
            cv::cvtColor(reference, gray_ref, cv::COLOR_BGR2GRAY);
            cv::GaussianBlur(gray_ref, gray_ref, cv::Size(5, 5), 0);
            ref_captured = true;
            std::cout << "Reference frame captured" << std::endl;
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
    if (!ref_captured) {
        std::cerr << "Failed to capture reference frame!" << std::endl;
        cap.release();
        ws_server.stop();
        ws_thread.join();
        return -1;
    }

    std::vector<cv::Point2f> prev_holes;
    const int max_holes = 100;
    const double min_hole_distance = 20.0;
    int frame_count = 0;
    const int ref_update_interval = 100;

    while (true) {
        auto start = std::chrono::high_resolution_clock::now();
        
        if (!cap.read(frame) || frame.empty()) {
            std::cerr << "Failed to read frame" << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            continue;
        }

        cv::cvtColor(frame, gray_cur, cv::COLOR_BGR2GRAY);
        cv::GaussianBlur(gray_cur, gray_cur, cv::Size(5, 5), 0);

        cv::absdiff(gray_ref, gray_cur, diff);
        cv::threshold(diff, diff, 25, 255, cv::THRESH_BINARY);
        cv::medianBlur(diff, diff, 7);
        
        cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(5, 5));
        cv::morphologyEx(diff, diff, cv::MORPH_OPEN, kernel);
        cv::morphologyEx(diff, diff, cv::MORPH_CLOSE, kernel);

        cv::adaptiveThreshold(gray_cur, binary, 255, cv::ADAPTIVE_THRESH_GAUSSIAN_C,
                            cv::THRESH_BINARY_INV, 11, 2);

        cv::Mat combined;
        cv::bitwise_and(diff, binary, combined);
        
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(combined.clone(), contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        bool new_hole_detected = false;
        for (const auto& contour : contours) {
            double area = cv::contourArea(contour);
            if (area < 8 || area > 1000) continue;

            cv::Rect bbox = cv::boundingRect(contour);
            double perimeter = cv::arcLength(contour, true);
            double roundness = 4 * CV_PI * area / (perimeter * perimeter);
            if (roundness < 0.6) continue;

            double intensity_diff = cv::mean(diff(bbox))[0] / 255.0;
            double contrast = std::abs(cv::mean(gray_cur(bbox))[0] - cv::mean(gray_ref(bbox))[0]) / 255.0;
            
            bool is_hole = nn.predict(intensity_diff, roundness, area / 100.0, contrast);
            
            if (is_hole) {
                cv::Point2f center(bbox.x + bbox.width / 2.0, bbox.y + bbox.height / 2.0);
                
                bool is_new = true;
                for (const auto& prev_hole : prev_holes) {
                    if (cv::norm(center - prev_hole) < min_hole_distance) {
                        is_new = false;
                        break;
                    }
                }
                
                if (is_new) {
                    prev_holes.push_back(center);
                    if (prev_holes.size() > max_holes) {
                        prev_holes.erase(prev_holes.begin());
                    }
                    
                    cv::circle(frame, center, 5, cv::Scalar(0, 0, 255), -1);
                    cv::rectangle(frame, bbox, cv::Scalar(0, 255, 0), 2);
                    
                    json j = {
                        {"x", center.x},
                        {"y", center.y},
                        {"area", area},
                        {"roundness", roundness}
                    };
                    broadcast(j.dump());
                    new_hole_detected = true;
                }
            }
        }

        frame_count++;
        if (frame_count % ref_update_interval == 0) {
            gray_cur.copyTo(gray_ref);
            std::cout << "Reference frame updated (Frame: " << frame_count << ")" << std::endl;
        }

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        double fps = 1000.0 / duration.count();
        
        std::string fps_text = "FPS: " + std::to_string(fps).substr(0, 4);
        std::string holes_text = "Holes: " + std::to_string(prev_holes.size());
        cv::putText(frame, fps_text, cv::Point(10, 30), cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(0, 255, 0), 2);
        cv::putText(frame, holes_text, cv::Point(10, 60), cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(0, 255, 0), 2);

        cv::imshow("Bullet Hole Detection", frame);
        cv::imshow("Combined Detection", combined);
        cv::imshow("Difference", diff);
        cv::imshow("Binary", binary);

        if (cv::waitKey(1) == 27) break;
    }

    cap.release();
    cv::destroyAllWindows();
    ws_server.stop();
    ws_thread.join();
    return 0;
}

*/































































#include <opencv2/opencv.hpp>
#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>
#include <nlohmann/json.hpp>
#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <random>
#include <set>

using websocketpp::connection_hdl;
typedef websocketpp::server<websocketpp::config::asio> server;
using json = nlohmann::json;

std::set<connection_hdl, std::owner_less<connection_hdl>> clients;
server ws_server;

void on_open(connection_hdl hdl) {
    clients.insert(hdl);
    std::cout << "Client connected" << std::endl;
}

void on_close(connection_hdl hdl) {
    clients.erase(hdl);
    std::cout << "Client disconnected" << std::endl;
}

void broadcast(const std::string& message) {
    for (auto& client : clients) {
        ws_server.send(client, message, websocketpp::frame::opcode::text);
    }
}

int find_camera_index() {
    for (int i = 0; i < 10; ++i) {
        cv::VideoCapture cap(i, cv::CAP_V4L2);
        if (cap.isOpened()) {
            std::cout << "Camera found at index " << i << " (V4L2)" << std::endl;
            return i;
        }

        cap = cv::VideoCapture(i);
        if (cap.isOpened()) {
            std::cout << "Camera found at index " << i << " (Default)" << std::endl;
            return i;
        }
    }
    return -1;
}

class NeuralNetwork {
private:
    std::vector<double> w_hidden;
    std::vector<double> w_output;
    double b_hidden, b_output;
    const int hidden_nodes = 8;

public:
    NeuralNetwork() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::normal_distribution<double> dist(0.0, 0.1);

        w_hidden.resize(4 * hidden_nodes);
        w_output.resize(hidden_nodes);
        for (auto& w : w_hidden) w = dist(gen);
        for (auto& w : w_output) w = dist(gen);
        b_hidden = dist(gen);
        b_output = dist(gen);
    }

    double sigmoid(double x) {
        return 1.0 / (1.0 + std::exp(-x));
    }

    bool predict(double intensity_diff, double roundness, double area, double contrast) {
        std::vector<double> inputs = {intensity_diff, roundness, area, contrast};
        std::vector<double> hidden(hidden_nodes, 0.0);

        for (int i = 0; i < hidden_nodes; ++i) {
            for (int j = 0; j < 4; ++j) {
                hidden[i] += inputs[j] * w_hidden[i * 4 + j];
            }
            hidden[i] = sigmoid(hidden[i] + b_hidden);
        }

        double output = 0.0;
        for (int i = 0; i < hidden_nodes; ++i) {
            output += hidden[i] * w_output[i];
        }
        output = sigmoid(output + b_output);

        return output > 0.18;
    }
};

int main() {
    std::thread ws_thread([]() {
        try {
            ws_server.set_open_handler(&on_open);
            ws_server.set_close_handler(&on_close);
            ws_server.init_asio();
            ws_server.listen(9000);
            ws_server.start_accept();
            std::cout << "WebSocket server started on port 9000" << std::endl;
            ws_server.run();
        } catch (const std::exception& e) {
            std::cerr << "WebSocket server error: " << e.what() << std::endl;
        }
    });
    ws_thread.detach();

    int cam_index = find_camera_index();
    if (cam_index == -1) return -1;
    cv::VideoCapture cap(cam_index);
    if (!cap.isOpened()) return -1;

    NeuralNetwork nn;
    std::vector<cv::Point2f> detectedHoles;

    cv::Mat frame, reference, ref_gray;
    cap.read(reference);
    cv::cvtColor(reference, ref_gray, cv::COLOR_BGR2GRAY);
    cv::GaussianBlur(ref_gray, ref_gray, cv::Size(5, 5), 0);

    while (true) {
        auto start = std::chrono::high_resolution_clock::now();

        cap.read(frame);
        if (frame.empty()) continue;

        cv::Mat gray, blurred, diff, binary;
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        cv::GaussianBlur(gray, blurred, cv::Size(5, 5), 0);
        cv::absdiff(ref_gray, blurred, diff);
        cv::threshold(diff, diff, 25, 255, cv::THRESH_BINARY);
        cv::medianBlur(diff, diff, 3);

        cv::adaptiveThreshold(gray, binary, 255, cv::ADAPTIVE_THRESH_GAUSSIAN_C,
                              cv::THRESH_BINARY_INV, 11, 2);

        cv::Mat combined;
        cv::bitwise_and(diff, binary, combined);

        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(combined.clone(), contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        for (const auto& contour : contours) {
            double area = cv::contourArea(contour);
            if (area < 10 || area > 500) continue;

            double perimeter = cv::arcLength(contour, true);
            double roundness = 4 * CV_PI * area / (perimeter * perimeter);
            if (roundness < 0.6) continue;

            cv::Rect bbox = cv::boundingRect(contour);
            cv::Point center(bbox.x + bbox.width / 2, bbox.y + bbox.height / 2);

            double intensity_diff = cv::mean(diff(bbox))[0] / 255.0;
            double contrast = cv::mean(binary(bbox))[0] / 255.0;

            bool is_hole = nn.predict(intensity_diff, roundness, area / 100.0, contrast);

            if (is_hole) {
                bool already_detected = false;
                for (auto& pt : detectedHoles) {
                    if (cv::norm(pt - cv::Point2f(center)) < 20) {
                        already_detected = true;
                        break;
                    }
                }

                if (!already_detected) {
                    detectedHoles.push_back(center);
                    json j;
                    j["x"] = center.x;
                    j["y"] = center.y;
                    j["area"] = area;
                    j["roundness"] = roundness;
                    j["time"] = std::chrono::system_clock::now().time_since_epoch().count();
                    broadcast(j.dump());

                    cv::circle(frame, center, 8, cv::Scalar(0, 0, 255), -1);
                }
            }
        }

        auto end = std::chrono::high_resolution_clock::now();
        double fps = 1000.0 / std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        cv::putText(frame, "FPS: " + std::to_string((int)fps), cv::Point(10, 30),
                    cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 0), 2);

        cv::imshow("Frame", frame);
        if (cv::waitKey(1) == 27) break;
    }

    cap.release();
    cv::destroyAllWindows();
    ws_server.stop();
    return 0;
}



























































































































































//////////////////////////////////////////// maus ile kordinat veren 
/*
#include <opencv2/opencv.hpp>
#include <iostream>
#include <set>
#include <thread>
#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>
#include <nlohmann/json.hpp>

using websocketpp::connection_hdl;
typedef websocketpp::server<websocketpp::config::asio> server;
using json = nlohmann::json;

server ws_server;
std::set<connection_hdl, std::owner_less<connection_hdl>> clients;
cv::Point clicked_point(-1, -1);
bool point_selected = false;

// WebSocket bağlantı handlerləri
void on_open(connection_hdl hdl) {
    clients.insert(hdl);
}

void on_close(connection_hdl hdl) {
    clients.erase(hdl);
}

void broadcast(const std::string& message) {
    for (const auto& client : clients) {
        try {
            ws_server.send(client, message, websocketpp::frame::opcode::text);
        } catch (const websocketpp::exception& e) {
            std::cerr << "WebSocket error: " << e.what() << std::endl;
        }
    }
}

// Mouse callback funksiyası
void onMouse(int event, int x, int y, int, void*) {
    if (event == cv::EVENT_LBUTTONDOWN) {
        clicked_point = cv::Point(x, y);
        point_selected = true;
        std::cout << "İşarələnən koordinat: (" << x << ", " << y << ")" << std::endl;

        json j = {
            {"x", x},
            {"y", y}
        };
        broadcast(j.dump());
    }
}

int main() {
    // WebSocket serveri ayrıca thread-də başladırıq
    std::thread ws_thread([]() {
        ws_server.init_asio();
        ws_server.set_open_handler(on_open);
        ws_server.set_close_handler(on_close);
        ws_server.listen(9000);
        ws_server.start_accept();
        ws_server.run();
    });

    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "Kamera açılmadı!" << std::endl;
        return -1;
    }

    cv::namedWindow("Kamera");
    cv::setMouseCallback("Kamera", onMouse);

    while (true) {
        cv::Mat frame;
        cap >> frame;
        if (frame.empty()) break;

        if (point_selected) {
            cv::circle(frame, clicked_point, 5, cv::Scalar(255, 0, 0), -1);
            cv::putText(frame, "(" + std::to_string(clicked_point.x) + ", " + std::to_string(clicked_point.y) + ")",
                        clicked_point + cv::Point(10, -10),
                        cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255, 0, 0), 1);
        }

        cv::imshow("Kamera", frame);
        if (cv::waitKey(1) == 27) break; // ESC düyməsi
    }

    cap.release();
    cv::destroyAllWindows();
    ws_server.stop();
    ws_thread.join();
    return 0;
}
*/







































































































































/*

#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

using namespace std;
using namespace cv;

#define WARMUP_FRAMES 20
#define MIN_CONTOUR_AREA 20
#define THRESHOLD_VALUE 15
#define MAX_CAMERA_PORT 10

int findAvailableCamera() {
    for (int i = 0; i < MAX_CAMERA_PORT; i++) {
        VideoCapture tempCap(i);
        Mat frame;
        if (tempCap.isOpened()) {
            tempCap >> frame;
            if (!frame.empty()) {
                tempCap.release();
                return i;
            }
        }
    }
    return -1;
}

Mat applyHighPassDFT(const Mat& gray) {
    Mat padded;
    int m = getOptimalDFTSize(gray.rows);
    int n = getOptimalDFTSize(gray.cols);
    copyMakeBorder(gray, padded, 0, m - gray.rows, 0, n - gray.cols, BORDER_CONSTANT, Scalar::all(0));

    Mat planes[] = { Mat_<float>(padded), Mat::zeros(padded.size(), CV_32F) };
    Mat complexI;
    merge(planes, 2, complexI);

    dft(complexI, complexI);

    int cx = complexI.cols / 2;
    int cy = complexI.rows / 2;

    Mat q0(complexI, Rect(0, 0, cx, cy));
    Mat q1(complexI, Rect(cx, 0, cx, cy));
    Mat q2(complexI, Rect(0, cy, cx, cy));
    Mat q3(complexI, Rect(cx, cy, cx, cy));

    Mat tmp;
    q0.copyTo(tmp); q3.copyTo(q0); tmp.copyTo(q3);
    q1.copyTo(tmp); q2.copyTo(q1); tmp.copyTo(q2);

    Mat mask = Mat::ones(complexI.size(), CV_32F);
    circle(mask, Point(cx, cy), 30, Scalar::all(0), -1);

    split(complexI, planes);
    planes[0] = planes[0].mul(mask);
    planes[1] = planes[1].mul(mask);
    merge(planes, 2, complexI);

    Mat invDFT, restored;
    idft(complexI, invDFT, DFT_SCALE | DFT_REAL_OUTPUT);
    normalize(invDFT, restored, 0, 255, NORM_MINMAX);
    restored.convertTo(restored, CV_8U);

    return restored;
}

int main() {
    int cameraPort = findAvailableCamera();
    if (cameraPort == -1) {
        cout << "❌ Uygun kamera bulunamadı!\n";
        return -1;
    }

    VideoCapture cap(cameraPort);
    if (!cap.isOpened()) {
        cout << "❌ Kamera açılamadı!\n";
        return -1;
    }

    for (int i = 0; i < WARMUP_FRAMES; i++) {
        Mat temp;
        cap >> temp;
        waitKey(30);
    }

    Mat frame1, gray1;
    cout << "📷 İlk görüntü üçün bir tuşa bas...\n";
    while (true) {
        cap >> frame1;
        imshow("İlk Görüntü", frame1);
        if (waitKey(30) >= 0) break;
    }
    destroyWindow("İlk Görüntü");

    cvtColor(frame1, gray1, COLOR_BGR2GRAY);
    GaussianBlur(gray1, gray1, Size(5, 5), 0);
    gray1 = applyHighPassDFT(gray1);

    Mat frame2, gray2;
    cout << "📷 İkinci görüntü üçün bir tuşa bas...\n";
    while (true) {
        cap >> frame2;
        imshow("İkinci Görüntü", frame2);
        if (waitKey(30) >= 0) break;
    }
    destroyWindow("İkinci Görüntü");

    cvtColor(frame2, gray2, COLOR_BGR2GRAY);
    GaussianBlur(gray2, gray2, Size(5, 5), 0);
    gray2 = applyHighPassDFT(gray2);

    Mat diff, thresh;
    absdiff(gray1, gray2, diff);
    threshold(diff, thresh, THRESHOLD_VALUE, 255, THRESH_BINARY);

    Mat kernel = getStructuringElement(MORPH_ELLIPSE, Size(3, 3));
    dilate(thresh, thresh, kernel);
    erode(thresh, thresh, kernel);

    vector<vector<Point>> contours;
    findContours(thresh, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    double maxArea = 0, minArea = DBL_MAX;
    Point2f maxCenter, minCenter;
    float maxRadius = 0, minRadius = 0;

    for (const auto& contour : contours) {
        double area = contourArea(contour);
        if (area < MIN_CONTOUR_AREA) continue;

        Point2f center;
        float radius;
        minEnclosingCircle(contour, center, radius);

        if (area > maxArea) {
            maxArea = area;
            maxCenter = center;
            maxRadius = radius;
        }

        if (area < minArea) {
            minArea = area;
            minCenter = center;
            minRadius = radius;
        }
    }

    Mat result = frame2.clone();

    if (maxArea > 0) {
        circle(result, maxCenter, static_cast<int>(maxRadius), Scalar(0, 0, 255), 2);
        circle(result, maxCenter, 3, Scalar(0, 0, 255), FILLED);
        cout << "🔴 Ən böyük fərq: (" << maxCenter.x << ", " << maxCenter.y << ") - Sahə: " << maxArea << endl;
    }

    if (minArea != DBL_MAX) {
        circle(result, minCenter, static_cast<int>(minRadius), Scalar(255, 0, 0), 2);
        circle(result, minCenter, 3, Scalar(255, 0, 0), FILLED);
        cout << "🔵 Ən zəif fərq: (" << minCenter.x << ", " << minCenter.y << ") - Sahə: " << minArea << endl;
    }

    imshow("Fərq", diff);
    imshow("Eşik", thresh);
    imshow("Sonuç", result);
    imwrite("sonuc_farklar.jpg", result);

    waitKey(0);
    cap.release();
    destroyAllWindows();

    return 0;
}
*/
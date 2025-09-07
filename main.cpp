#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main() {
    VideoCapture cap("input.mp4");
    if (!cap.isOpened()) {
        cerr << "Error opening video file\n";
        return -1;
    }

    // Get video properties
    int width  = static_cast<int>(cap.get(CAP_PROP_FRAME_WIDTH));
    int height = static_cast<int>(cap.get(CAP_PROP_FRAME_HEIGHT));
    double fps = cap.get(CAP_PROP_FPS);
    int totalFrames = static_cast<int>(cap.get(CAP_PROP_FRAME_COUNT));

    VideoWriter out("output.mp4", VideoWriter::fourcc('a','v','c','1'), fps, Size(width, height));

    // Load overlay images
    Mat logo = imread("logo.png", IMREAD_UNCHANGED);
    Mat sponsor = imread("sponsor.png", IMREAD_UNCHANGED);
    Mat sponsorShort = imread("sponsor_short.png", IMREAD_UNCHANGED);

    if (logo.empty() || sponsor.empty() || sponsorShort.empty()) {
        cerr << "Error loading overlay images\n";
        return -1;
    }

    // Precompute positions
    Point logoPos(width - logo.cols - 10, 10);                // top-right
    Point sponsorPos((width - sponsor.cols) / 2, (height - sponsor.rows) / 2); // center
    Point bottomPos((width - sponsor.cols) / 2, height - sponsor.rows - 50);   // bottom middle

    Mat frame;
    int frameNum = 0;

    while (cap.read(frame)) {
        double timeSec = frameNum / fps;
        Mat display = frame.clone();

        // Always show logo
        logo.copyTo(display(Rect(logoPos, logo.size())));

        // Sponsor 2s at start
        if (timeSec >= 0 && timeSec < 2) {
            sponsor.copyTo(display(Rect(sponsorPos, sponsor.size())));
        }

        // Sponsor at 6:00
        if (timeSec >= 360 && timeSec < 380) {
            sponsor.copyTo(display(Rect(sponsorPos, sponsor.size())));
        }

        // Sponsor at 25:00
        if (timeSec >= 1500 && timeSec < 1520) {
            sponsor.copyTo(display(Rect(sponsorPos, sponsor.size())));
        }

        // Every 5 minutes show sponsor bottom for 20 sec
        if (fmod(timeSec, 300) < 20) {
            sponsor.copyTo(display(Rect(bottomPos, sponsor.size())));
        }

        // Before 20 sec of end
        if (timeSec >= (totalFrames / fps) - 20) {
            sponsorShort.copyTo(display(Rect(sponsorPos, sponsorShort.size())));
        }

        out.write(display);
        frameNum++;
    }

    cap.release();
    out.release();

    cout << "Video saved as output.mp4\n";
    return 0;
}

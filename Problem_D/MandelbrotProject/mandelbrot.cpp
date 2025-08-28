#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <string>
#include <cmath>

void get_color(int iter, int max_iter, int& r, int& g, int& b) {
    if (iter == max_iter) {
        r = g = b = 0;
    } else {
        double frac = static_cast<double>(iter) / max_iter;
        r = static_cast<int>(9.0 * (1 - frac) * frac * frac * frac * 255);
        g = static_cast<int>(15.0 * (1 - frac) * (1 - frac) * frac * frac * 255);
        b = static_cast<int>(8.5 * (1 - frac) * (1 - frac) * (1 - frac) * frac * 255);
    }
}

int main(int argc, char** argv) {
    if (argc != 9) {
        std::cerr << "Usage: ./mandelbrot <img_width> <img_height> <xmin> <xmax> <ymin> <ymax> <max_iterations> <output_file>\n";
        return 1;
    }

    int width = std::stoi(argv[1]);
    int height = std::stoi(argv[2]);
    double xmin = std::stod(argv[3]);
    double xmax = std::stod(argv[4]);
    double ymin = std::stod(argv[5]);
    double ymax = std::stod(argv[6]);
    int max_iter = std::stoi(argv[7]);
    std::string outfile = argv[8];

    std::vector<std::vector<int>> iters(height, std::vector<int>(width));

    const int num_threads = 8;
    std::vector<std::thread> threads;
    int rows_per_thread = height / num_threads;
    int remainder = height % num_threads;
    int start_row = 0;

    auto compute_rows = [&](int start, int end) {
        for (int py = start; py < end; ++py) {
            for (int px = 0; px < width; ++px) {
                double x = xmin + (xmax - xmin) * px / (width - 1.0);
                double y = ymax - (ymax - ymin) * py / (height - 1.0);
                double zr = 0.0, zi = 0.0;
                int iter = 0;
                while (iter < max_iter && zr * zr + zi * zi <= 4.0) {
                    double temp = zr * zr - zi * zi + x;
                    zi = 2.0 * zr * zi + y;
                    zr = temp;
                    ++iter;
                }
                iters[py][px] = iter;
            }
        }
    };

    for (int i = 0; i < num_threads; ++i) {
        int extra = (i < remainder) ? 1 : 0;
        int end_row = start_row + rows_per_thread + extra;
        threads.emplace_back(compute_rows, start_row, end_row);
        start_row = end_row;
    }

    for (auto& t : threads) {
        t.join();
    }

    std::ofstream out(outfile);
    if (!out) {
        std::cerr << "Error opening output file.\n";
        return 1;
    }
    out << "P3\n" << width << " " << height << "\n255\n";
    for (int py = 0; py < height; ++py) {
        for (int px = 0; px < width; ++px) {
            int r, g, b;
            get_color(iters[py][px], max_iter, r, g, b);
            out << r << " " << g << " " << b << " ";
        }
        out << "\n";
    }
    out.close();

    std::cout << "Mandelbrot image saved to " << outfile << std::endl;
    return 0;
}
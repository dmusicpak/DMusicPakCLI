#ifndef CLI_UI_H
#define CLI_UI_H

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>

#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
#endif

namespace cli {

// ANSI Color codes
namespace color {
    const std::string RESET = "\033[0m";
    const std::string BOLD = "\033[1m";
    const std::string DIM = "\033[2m";
    const std::string UNDERLINE = "\033[4m";

    const std::string BLACK = "\033[30m";
    const std::string RED = "\033[31m";
    const std::string GREEN = "\033[32m";
    const std::string YELLOW = "\033[33m";
    const std::string BLUE = "\033[34m";
    const std::string MAGENTA = "\033[35m";
    const std::string CYAN = "\033[36m";
    const std::string WHITE = "\033[37m";

    const std::string BG_BLACK = "\033[40m";
    const std::string BG_RED = "\033[41m";
    const std::string BG_GREEN = "\033[42m";
    const std::string BG_YELLOW = "\033[43m";
    const std::string BG_BLUE = "\033[44m";
    const std::string BG_MAGENTA = "\033[45m";
    const std::string BG_CYAN = "\033[46m";
    const std::string BG_WHITE = "\033[47m";

    const std::string BRIGHT_BLACK = "\033[90m";
    const std::string BRIGHT_RED = "\033[91m";
    const std::string BRIGHT_GREEN = "\033[92m";
    const std::string BRIGHT_YELLOW = "\033[93m";
    const std::string BRIGHT_BLUE = "\033[94m";
    const std::string BRIGHT_MAGENTA = "\033[95m";
    const std::string BRIGHT_CYAN = "\033[96m";
    const std::string BRIGHT_WHITE = "\033[97m";
}

// Box drawing characters
namespace box {
    const std::string TL = "╔";  // Top left
    const std::string TR = "╗";  // Top right
    const std::string BL = "╚";  // Bottom left
    const std::string BR = "╝";  // Bottom right
    const std::string H = "═";   // Horizontal
    const std::string V = "║";   // Vertical
    const std::string VR = "╠";  // Vertical right
    const std::string VL = "╣";  // Vertical left
    const std::string HU = "╩";  // Horizontal up
    const std::string HD = "╦";  // Horizontal down
    const std::string CROSS = "╬"; // Cross
}

// Icons
namespace icon {
    const std::string CHECK = "✓";
    const std::string CROSS = "✗";
    const std::string ARROW = "→";
    const std::string BULLET = "•";
    const std::string STAR = "★";
    const std::string MUSIC = "♫";
    const std::string FOLDER = "📁";
    const std::string FILE = "📄";
    const std::string IMAGE = "🖼️";
    const std::string INFO = "ℹ";
    const std::string WARNING = "⚠";
    const std::string ERROR_ICON = "✖";
}

// Initialize console (for Windows)
inline void init() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
#endif
}

// Clear screen
inline void clear() {
#ifdef _WIN32
    system("cls");
#else
    std::cout << "\033[2J\033[H";
#endif
}

// Get terminal width
inline int get_terminal_width() {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    return csbi.srWindow.Right - csbi.srWindow.Left + 1;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    return w.ws_col;
#endif
}

// Print centered text
inline void print_centered(const std::string& text, const std::string& color_code = "") {
    int width = get_terminal_width();
    int padding = (width - text.length()) / 2;
    if (padding < 0) padding = 0;
    std::cout << std::string(padding, ' ') << color_code << text << color::RESET << std::endl;
}

// Print a horizontal line
inline void print_line(char c = '=', const std::string& color_code = "") {
    int width = get_terminal_width();
    std::cout << color_code << std::string(width, c) << color::RESET << std::endl;
}

// Print a box
inline void print_box(const std::string& title, const std::vector<std::string>& lines,
                     const std::string& color_code = color::CYAN) {
    int max_len = title.length();
    for (const auto& line : lines) {
        if (line.length() > max_len) max_len = line.length();
    }

    int box_width = max_len + 4;

    // Top border
    std::cout << color_code << box::TL << std::string(box_width - 2, box::H[0]) << box::TR << color::RESET << std::endl;

    // Title
    std::cout << color_code << box::V << color::RESET << " "
              << color::BOLD << color::BRIGHT_WHITE << title << color::RESET
              << std::string(box_width - title.length() - 3, ' ')
              << color_code << box::V << color::RESET << std::endl;

    // Separator
    std::cout << color_code << box::VR << std::string(box_width - 2, box::H[0]) << box::VL << color::RESET << std::endl;

    // Content
    for (const auto& line : lines) {
        std::cout << color_code << box::V << color::RESET << " "
                  << line << std::string(box_width - line.length() - 3, ' ')
                  << color_code << box::V << color::RESET << std::endl;
    }

    // Bottom border
    std::cout << color_code << box::BL << std::string(box_width - 2, box::H[0]) << box::BR << color::RESET << std::endl;
}

// Print header with logo
inline void print_header() {
    clear();
    std::cout << std::endl;
    print_centered("╔═══════════════════════════════════════════════════════════╗", color::BRIGHT_CYAN);
    print_centered("║         " + icon::MUSIC + "  DMusicPak Creator CLI  " + icon::MUSIC + "         ║", color::BRIGHT_CYAN);
    print_centered("║             Create Beautiful Music Packages             ║", color::BRIGHT_CYAN);
    print_centered("╚═══════════════════════════════════════════════════════════╝", color::BRIGHT_CYAN);
    std::cout << std::endl;
}

// Print success message
inline void print_success(const std::string& message) {
    std::cout << color::BRIGHT_GREEN << icon::CHECK << " " << message << color::RESET << std::endl;
}

// Print error message
inline void print_error(const std::string& message) {
    std::cout << color::BRIGHT_RED << icon::ERROR_ICON << " " << message << color::RESET << std::endl;
}

// Print warning message
inline void print_warning(const std::string& message) {
    std::cout << color::BRIGHT_YELLOW << icon::WARNING << " " << message << color::RESET << std::endl;
}

// Print info message
inline void print_info(const std::string& message) {
    std::cout << color::BRIGHT_BLUE << icon::INFO << " " << message << color::RESET << std::endl;
}

// Print step
inline void print_step(int step, int total, const std::string& message) {
    std::cout << color::BRIGHT_MAGENTA << "["
              << color::BRIGHT_WHITE << step << color::BRIGHT_MAGENTA << "/"
              << color::BRIGHT_WHITE << total << color::BRIGHT_MAGENTA << "] "
              << color::BRIGHT_WHITE << message << color::RESET << std::endl;
}

// Print progress bar
inline void print_progress(int current, int total, const std::string& label = "") {
    int width = 50;
    float progress = (float)current / total;
    int pos = width * progress;

    std::cout << "\r" << color::BRIGHT_CYAN << label << " [";
    for (int i = 0; i < width; ++i) {
        if (i < pos) std::cout << color::BRIGHT_GREEN << "█";
        else if (i == pos) std::cout << color::GREEN << "█";
        else std::cout << color::DIM << "░";
    }
    std::cout << color::BRIGHT_CYAN << "] "
              << color::BRIGHT_WHITE << std::setw(3) << (int)(progress * 100) << "%"
              << color::RESET << std::flush;

    if (current == total) std::cout << std::endl;
}

// Get input with prompt
inline std::string get_input(const std::string& prompt, const std::string& default_value = "") {
    std::cout << color::BRIGHT_YELLOW << icon::ARROW << " " << prompt;
    if (!default_value.empty()) {
        std::cout << color::DIM << " [" << default_value << "]";
    }
    std::cout << color::BRIGHT_WHITE << ": " << color::RESET;

    std::string input;
    std::getline(std::cin, input);

    if (input.empty() && !default_value.empty()) {
        return default_value;
    }

    return input;
}

// Get yes/no confirmation
inline bool confirm(const std::string& prompt, bool default_yes = true) {
    std::string options = default_yes ? "[Y/n]" : "[y/N]";
    std::cout << color::BRIGHT_YELLOW << icon::ARROW << " " << prompt
              << " " << color::DIM << options << color::BRIGHT_WHITE << ": " << color::RESET;

    std::string input;
    std::getline(std::cin, input);

    if (input.empty()) return default_yes;

    char first = tolower(input[0]);
    return first == 'y';
}

// Print menu
inline int print_menu(const std::string& title, const std::vector<std::string>& options) {
    std::cout << std::endl;
    std::cout << color::BRIGHT_CYAN << color::BOLD << title << color::RESET << std::endl;
    std::cout << color::BRIGHT_CYAN << std::string(title.length(), '-') << color::RESET << std::endl;

    for (size_t i = 0; i < options.size(); ++i) {
        std::cout << color::BRIGHT_YELLOW << "  " << (i + 1) << ". "
                  << color::BRIGHT_WHITE << options[i] << color::RESET << std::endl;
    }

    std::cout << std::endl;
    std::cout << color::BRIGHT_YELLOW << icon::ARROW << " Select option: " << color::RESET;

    int choice;
    std::cin >> choice;
    std::cin.ignore(10000, '\n');

    return choice;
}

// Wait for key press
inline void wait_for_key(const std::string& message = "Press Enter to continue...") {
    std::cout << std::endl << color::DIM << message << color::RESET;
    std::cin.ignore(10000, '\n');
}

// Print file info
inline void print_file_info(const std::string& label, const std::string& value) {
    std::cout << color::BRIGHT_CYAN << "  " << label << ": "
              << color::BRIGHT_WHITE << value << color::RESET << std::endl;
}

// Format file size
inline std::string format_size(size_t bytes) {
    const char* units[] = {"B", "KB", "MB", "GB"};
    int unit = 0;
    double size = bytes;

    while (size >= 1024 && unit < 3) {
        size /= 1024;
        unit++;
    }

    std::stringstream ss;
    ss << std::fixed << std::setprecision(2) << size << " " << units[unit];
    return ss.str();
}

// Format duration
inline std::string format_duration(uint32_t ms) {
    int seconds = ms / 1000;
    int minutes = seconds / 60;
    seconds = seconds % 60;

    std::stringstream ss;
    ss << minutes << ":" << std::setw(2) << std::setfill('0') << seconds;
    return ss.str();
}

} // namespace cli

#endif // CLI_UI_H
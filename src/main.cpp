#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstring>
#include <sys/stat.h>
#include "../cli_ui.h"
#include <dmusicpak/dmusicpak.h>

// Check if file exists
bool file_exists(const std::string& filename) {
    struct stat buffer;
    return (stat(filename.c_str(), &buffer) == 0);
}

// Read file into buffer
bool read_file(const std::string& filename, std::vector<uint8_t>& buffer) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        return false;
    }

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    buffer.resize(size);
    if (!file.read(reinterpret_cast<char*>(buffer.data()), size)) {
        return false;
    }

    return true;
}

// Create package step by step
void create_package_wizard() {
    cli::print_header();
    cli::print_info("Starting Step-by-Step Package Creation Wizard");
    std::cout << std::endl;

    // Create package
    dmusicpak_package_t* package = dmusicpak_create();
    if (!package) {
        cli::print_error("Failed to create package!");
        cli::wait_for_key();
        return;
    }

    // Step 1: Metadata
    cli::print_step(1, 5, "Enter Music Metadata");
    std::cout << std::string(60, '-') << std::endl;

    dmusicpak_metadata_t metadata = {0};

    std::string title = cli::get_input("Song Title", "Untitled");
    std::string artist = cli::get_input("Artist Name", "Unknown Artist");
    std::string album = cli::get_input("Album Name (optional)", "");
    std::string genre = cli::get_input("Genre (optional)", "");
    std::string year = cli::get_input("Year (optional)", "");
    std::string comment = cli::get_input("Comment (optional)", "");

    std::string duration_str = cli::get_input("Duration in seconds", "180");
    std::string bitrate_str = cli::get_input("Bitrate (kbps)", "320");
    std::string sample_rate_str = cli::get_input("Sample Rate (Hz)", "44100");
    std::string channels_str = cli::get_input("Channels", "2");

    // Allocate and copy strings
    metadata.title = strdup(title.c_str());
    metadata.artist = strdup(artist.c_str());
    metadata.album = album.empty() ? nullptr : strdup(album.c_str());
    metadata.genre = genre.empty() ? nullptr : strdup(genre.c_str());
    metadata.year = year.empty() ? nullptr : strdup(year.c_str());
    metadata.comment = comment.empty() ? nullptr : strdup(comment.c_str());
    metadata.duration_ms = std::stoi(duration_str) * 1000;
    metadata.bitrate = std::stoi(bitrate_str);
    metadata.sample_rate = std::stoi(sample_rate_str);
    metadata.channels = std::stoi(channels_str);

    if (dmusicpak_set_metadata(package, &metadata) != DMUSICPAK_OK) {
        cli::print_error("Failed to set metadata!");
    } else {
        cli::print_success("Metadata saved successfully!");
    }

    std::cout << std::endl;

    // Step 2: Audio File
    cli::print_step(2, 5, "Add Audio File");
    std::cout << std::string(60, '-') << std::endl;

    if (cli::confirm("Do you want to add an audio file?", true)) {
        std::string audio_path = cli::get_input("Audio file path (MP3, FLAC, etc.)");

        if (file_exists(audio_path)) {
            std::vector<uint8_t> audio_data;
            if (read_file(audio_path, audio_data)) {
                dmusicpak_audio_t audio = {0};

                // Extract filename from path
                size_t last_slash = audio_path.find_last_of("/\\");
                std::string filename = (last_slash != std::string::npos)
                    ? audio_path.substr(last_slash + 1) : audio_path;

                audio.source_filename = strdup(filename.c_str());
                audio.data = audio_data.data();
                audio.size = audio_data.size();

                if (dmusicpak_set_audio(package, &audio) == DMUSICPAK_OK) {
                    cli::print_success("Audio file added (" + cli::format_size(audio_data.size()) + ")");
                } else {
                    cli::print_error("Failed to add audio file!");
                }

                free(audio.source_filename);
            } else {
                cli::print_error("Failed to read audio file!");
            }
        } else {
            cli::print_warning("File not found, skipping audio...");
        }
    } else {
        cli::print_info("Skipping audio file...");
    }

    std::cout << std::endl;

    // Step 3: Lyrics
    cli::print_step(3, 5, "Add Lyrics");
    std::cout << std::string(60, '-') << std::endl;

    if (cli::confirm("Do you want to add lyrics?", false)) {
        std::vector<std::string> format_options = {
            "LRC (ESLyric Enhanced)",
            "LRC (Word-by-Word)",
            "LRC (Line-by-Line)",
            "SRT (SubRip)",
            "ASS (Advanced SubStation Alpha)"
        };

        int format_choice = cli::print_menu("Select lyrics format:", format_options);

        lyric_format_t format = LYRIC_FORMAT_LRC_LINE_BY_LINE;
        switch (format_choice) {
            case 1: format = LYRIC_FORMAT_LRC_ESLYRIC; break;
            case 2: format = LYRIC_FORMAT_LRC_WORD_BY_WORD; break;
            case 3: format = LYRIC_FORMAT_LRC_LINE_BY_LINE; break;
            case 4: format = LYRIC_FORMAT_SRT; break;
            case 5: format = LYRIC_FORMAT_ASS; break;
            default:
                cli::print_warning("Invalid choice, using LRC Line-by-Line");
                break;
        }

        std::string lyrics_path = cli::get_input("Lyrics file path (.lrc, .srt, .ass)");

        if (file_exists(lyrics_path)) {
            std::vector<uint8_t> lyrics_data;
            if (read_file(lyrics_path, lyrics_data)) {
                dmusicpak_lyrics_t lyrics = {0};
                lyrics.format = format;
                lyrics.data = lyrics_data.data();
                lyrics.size = lyrics_data.size();

                if (dmusicpak_set_lyrics(package, &lyrics) == DMUSICPAK_OK) {
                    cli::print_success("Lyrics added (" + cli::format_size(lyrics_data.size()) + ")");
                } else {
                    cli::print_error("Failed to add lyrics!");
                }
            } else {
                cli::print_error("Failed to read lyrics file!");
            }
        } else {
            cli::print_warning("File not found, skipping lyrics...");
        }
    } else {
        cli::print_info("Skipping lyrics...");
    }

    std::cout << std::endl;

    // Step 4: Cover Art
    cli::print_step(4, 5, "Add Cover Art");
    std::cout << std::string(60, '-') << std::endl;

    if (cli::confirm("Do you want to add cover art?", false)) {
        std::vector<std::string> cover_options = {
            "JPEG",
            "PNG",
            "WebP",
            "BMP"
        };

        int cover_choice = cli::print_menu("Select image format:", cover_options);

        cover_format_t cover_format = COVER_FORMAT_JPEG;
        switch (cover_choice) {
            case 1: cover_format = COVER_FORMAT_JPEG; break;
            case 2: cover_format = COVER_FORMAT_PNG; break;
            case 3: cover_format = COVER_FORMAT_WEBP; break;
            case 4: cover_format = COVER_FORMAT_BMP; break;
            default:
                cli::print_warning("Invalid choice, using JPEG");
                break;
        }

        std::string cover_path = cli::get_input("Cover image path (.jpg, .png, etc.)");

        if (file_exists(cover_path)) {
            std::vector<uint8_t> cover_data;
            if (read_file(cover_path, cover_data)) {
                std::string width_str = cli::get_input("Image width (pixels)", "1000");
                std::string height_str = cli::get_input("Image height (pixels)", "1000");

                dmusicpak_cover_t cover = {0};
                cover.format = cover_format;
                cover.data = cover_data.data();
                cover.size = cover_data.size();
                cover.width = std::stoi(width_str);
                cover.height = std::stoi(height_str);

                if (dmusicpak_set_cover(package, &cover) == DMUSICPAK_OK) {
                    cli::print_success("Cover art added (" + cli::format_size(cover_data.size()) + ")");
                } else {
                    cli::print_error("Failed to add cover art!");
                }
            } else {
                cli::print_error("Failed to read cover image!");
            }
        } else {
            cli::print_warning("File not found, skipping cover art...");
        }
    } else {
        cli::print_info("Skipping cover art...");
    }

    std::cout << std::endl;

    // Step 5: Save Package
    cli::print_step(5, 5, "Save Package");
    std::cout << std::string(60, '-') << std::endl;

    std::string output_path = cli::get_input("Output filename", title + ".dmusicpak");

    cli::print_info("Saving package...");

    if (dmusicpak_save(package, output_path.c_str()) == DMUSICPAK_OK) {
        std::cout << std::endl;
        cli::print_success("Package created successfully!");
        cli::print_file_info("Output file", output_path);

        // Get file size
        struct stat st;
        if (stat(output_path.c_str(), &st) == 0) {
            cli::print_file_info("File size", cli::format_size(st.st_size));
        }
    } else {
        cli::print_error("Failed to save package!");
    }

    // Cleanup
    free(metadata.title);
    free(metadata.artist);
    if (metadata.album) free(metadata.album);
    if (metadata.genre) free(metadata.genre);
    if (metadata.year) free(metadata.year);
    if (metadata.comment) free(metadata.comment);
    dmusicpak_free(package);

    std::cout << std::endl;
    cli::wait_for_key();
}

// View package info
void view_package_info() {
    cli::print_header();
    cli::print_info("View Package Information");
    std::cout << std::endl;

    std::string filename = cli::get_input("Package filename (.dmusicpak)");

    if (!file_exists(filename)) {
        cli::print_error("File not found!");
        cli::wait_for_key();
        return;
    }

    dmusicpak_package_t* package = dmusicpak_load(filename.c_str());
    if (!package) {
        cli::print_error("Failed to load package!");
        cli::wait_for_key();
        return;
    }

    std::cout << std::endl;
    cli::print_success("Package loaded successfully!");
    std::cout << std::endl;

    // Get metadata
    dmusicpak_metadata_t metadata = {0};
    if (dmusicpak_get_metadata(package, &metadata) == DMUSICPAK_OK) {
        std::cout << cli::color::BRIGHT_CYAN << cli::color::BOLD
                  << "📀 METADATA" << cli::color::RESET << std::endl;
        std::cout << cli::color::BRIGHT_CYAN << std::string(60, '-') << cli::color::RESET << std::endl;

        if (metadata.title) cli::print_file_info("Title", metadata.title);
        if (metadata.artist) cli::print_file_info("Artist", metadata.artist);
        if (metadata.album) cli::print_file_info("Album", metadata.album);
        if (metadata.genre) cli::print_file_info("Genre", metadata.genre);
        if (metadata.year) cli::print_file_info("Year", metadata.year);
        if (metadata.duration_ms > 0)
            cli::print_file_info("Duration", cli::format_duration(metadata.duration_ms));
        if (metadata.bitrate > 0)
            cli::print_file_info("Bitrate", std::to_string(metadata.bitrate) + " kbps");
        if (metadata.sample_rate > 0)
            cli::print_file_info("Sample Rate", std::to_string(metadata.sample_rate) + " Hz");
        if (metadata.channels > 0)
            cli::print_file_info("Channels", std::to_string(metadata.channels));

        dmusicpak_free_metadata(&metadata);
        std::cout << std::endl;
    }

    // Check audio
    dmusicpak_audio_t audio = {0};
    if (dmusicpak_get_audio(package, &audio) == DMUSICPAK_OK) {
        std::cout << cli::color::BRIGHT_GREEN << cli::color::BOLD
                  << "🎵 AUDIO" << cli::color::RESET << std::endl;
        std::cout << cli::color::BRIGHT_GREEN << std::string(60, '-') << cli::color::RESET << std::endl;

        if (audio.source_filename)
            cli::print_file_info("Source File", audio.source_filename);
        cli::print_file_info("Size", cli::format_size(audio.size));

        dmusicpak_free_audio(&audio);
        std::cout << std::endl;
    }

    // Check lyrics
    dmusicpak_lyrics_t lyrics = {0};
    if (dmusicpak_get_lyrics(package, &lyrics) == DMUSICPAK_OK) {
        std::cout << cli::color::BRIGHT_YELLOW << cli::color::BOLD
                  << "📝 LYRICS" << cli::color::RESET << std::endl;
        std::cout << cli::color::BRIGHT_YELLOW << std::string(60, '-') << cli::color::RESET << std::endl;

        std::string format_name;
        switch (lyrics.format) {
            case LYRIC_FORMAT_LRC_ESLYRIC: format_name = "LRC (ESLyric)"; break;
            case LYRIC_FORMAT_LRC_WORD_BY_WORD: format_name = "LRC (Word-by-Word)"; break;
            case LYRIC_FORMAT_LRC_LINE_BY_LINE: format_name = "LRC (Line-by-Line)"; break;
            case LYRIC_FORMAT_SRT: format_name = "SRT"; break;
            case LYRIC_FORMAT_ASS: format_name = "ASS"; break;
            default: format_name = "Unknown"; break;
        }

        cli::print_file_info("Format", format_name);
        cli::print_file_info("Size", cli::format_size(lyrics.size));

        dmusicpak_free_lyrics(&lyrics);
        std::cout << std::endl;
    }

    // Check cover
    dmusicpak_cover_t cover = {0};
    if (dmusicpak_get_cover(package, &cover) == DMUSICPAK_OK) {
        std::cout << cli::color::BRIGHT_MAGENTA << cli::color::BOLD
                  << "🖼️  COVER ART" << cli::color::RESET << std::endl;
        std::cout << cli::color::BRIGHT_MAGENTA << std::string(60, '-') << cli::color::RESET << std::endl;

        std::string format_name;
        switch (cover.format) {
            case COVER_FORMAT_JPEG: format_name = "JPEG"; break;
            case COVER_FORMAT_PNG: format_name = "PNG"; break;
            case COVER_FORMAT_WEBP: format_name = "WebP"; break;
            case COVER_FORMAT_BMP: format_name = "BMP"; break;
            default: format_name = "Unknown"; break;
        }

        cli::print_file_info("Format", format_name);
        cli::print_file_info("Dimensions",
            std::to_string(cover.width) + "x" + std::to_string(cover.height));
        cli::print_file_info("Size", cli::format_size(cover.size));

        dmusicpak_free_cover(&cover);
        std::cout << std::endl;
    }

    dmusicpak_free(package);
    cli::wait_for_key();
}

// Extract package contents
void extract_package() {
    cli::print_header();
    cli::print_info("Extract Package Contents");
    std::cout << std::endl;

    std::string filename = cli::get_input("Package filename (.dmusicpak)");

    if (!file_exists(filename)) {
        cli::print_error("File not found!");
        cli::wait_for_key();
        return;
    }

    dmusicpak_package_t* package = dmusicpak_load(filename.c_str());
    if (!package) {
        cli::print_error("Failed to load package!");
        cli::wait_for_key();
        return;
    }

    std::string output_dir = cli::get_input("Output directory", ".");

    std::cout << std::endl;
    cli::print_info("Extracting contents...");
    std::cout << std::endl;

    int extracted = 0;

    // Extract audio
    dmusicpak_audio_t audio = {0};
    if (dmusicpak_get_audio(package, &audio) == DMUSICPAK_OK) {
        std::string audio_filename = output_dir + "/" +
            (audio.source_filename ? audio.source_filename : "audio.dat");

        std::ofstream audio_file(audio_filename, std::ios::binary);
        if (audio_file.is_open()) {
            audio_file.write(reinterpret_cast<const char*>(audio.data), audio.size);
            audio_file.close();
            cli::print_success("Extracted: " + audio_filename);
            extracted++;
        }

        dmusicpak_free_audio(&audio);
    }

    // Extract lyrics
    dmusicpak_lyrics_t lyrics = {0};
    if (dmusicpak_get_lyrics(package, &lyrics) == DMUSICPAK_OK) {
        std::string ext;
        switch (lyrics.format) {
            case LYRIC_FORMAT_SRT: ext = ".srt"; break;
            case LYRIC_FORMAT_ASS: ext = ".ass"; break;
            default: ext = ".lrc"; break;
        }

        std::string lyrics_filename = output_dir + "/lyrics" + ext;

        std::ofstream lyrics_file(lyrics_filename, std::ios::binary);
        if (lyrics_file.is_open()) {
            lyrics_file.write(reinterpret_cast<const char*>(lyrics.data), lyrics.size);
            lyrics_file.close();
            cli::print_success("Extracted: " + lyrics_filename);
            extracted++;
        }

        dmusicpak_free_lyrics(&lyrics);
    }

    // Extract cover
    dmusicpak_cover_t cover = {0};
    if (dmusicpak_get_cover(package, &cover) == DMUSICPAK_OK) {
        std::string ext;
        switch (cover.format) {
            case COVER_FORMAT_JPEG: ext = ".jpg"; break;
            case COVER_FORMAT_PNG: ext = ".png"; break;
            case COVER_FORMAT_WEBP: ext = ".webp"; break;
            case COVER_FORMAT_BMP: ext = ".bmp"; break;
            default: ext = ".jpg"; break;
        }

        std::string cover_filename = output_dir + "/cover" + ext;

        std::ofstream cover_file(cover_filename, std::ios::binary);
        if (cover_file.is_open()) {
            cover_file.write(reinterpret_cast<const char*>(cover.data), cover.size);
            cover_file.close();
            cli::print_success("Extracted: " + cover_filename);
            extracted++;
        }

        dmusicpak_free_cover(&cover);
    }

    std::cout << std::endl;
    if (extracted > 0) {
        cli::print_success("Extraction complete! " + std::to_string(extracted) + " file(s) extracted.");
    } else {
        cli::print_warning("No content found to extract.");
    }

    dmusicpak_free(package);
    cli::wait_for_key();
}

// Show about information
void show_about() {
    cli::print_header();

    std::vector<std::string> info = {
        "A powerful CLI tool for creating and managing",
        "DMusicPak music packages with ease.",
        "",
        "Version: " + std::string(dmusicpak_version()),
        "Platform: Cross-platform (Windows/Linux/macOS)",
        "",
        "Features:",
        "  • Step-by-step package creation",
        "  • Support for multiple formats",
        "  • Beautiful terminal UI",
        "  • Package inspection & extraction",
        "",
        "Developed by 64Hz Games",
        "Contact: 1067823908@qq.com"
    };

    cli::print_box("About DMusicPak Creator", info, cli::color::BRIGHT_MAGENTA);

    std::cout << std::endl;
    cli::wait_for_key();
}

// Main menu
void main_menu() {
    while (true) {
        cli::print_header();

        std::vector<std::string> options = {
            cli::icon::MUSIC + " Create New Package (Step-by-Step)",
            cli::icon::INFO + " View Package Info",
            cli::icon::FOLDER + " Extract Package Contents",
            cli::icon::STAR + " About",
            cli::icon::CROSS + " Exit"
        };

        int choice = cli::print_menu("Main Menu", options);

        switch (choice) {
            case 1:
                create_package_wizard();
                break;
            case 2:
                view_package_info();
                break;
            case 3:
                extract_package();
                break;
            case 4:
                show_about();
                break;
            case 5:
                cli::clear();
                cli::print_success("Thank you for using DMusicPak Creator! Goodbye!");
                std::cout << std::endl;
                return;
            default:
                cli::print_error("Invalid option! Please try again.");
                cli::wait_for_key();
                break;
        }
    }
}

int main(int argc, char* argv[]) {
    cli::init();

    // If file is provided as argument, show its info
    if (argc > 1) {
        std::string filename = argv[1];
        if (file_exists(filename)) {
            dmusicpak_package_t* package = dmusicpak_load(filename.c_str());
            if (package) {
                cli::print_header();
                cli::print_success("Loaded: " + filename);
                std::cout << std::endl;

                // Show quick info
                dmusicpak_metadata_t metadata = {0};
                if (dmusicpak_get_metadata(package, &metadata) == DMUSICPAK_OK) {
                    if (metadata.title)
                        std::cout << cli::color::BRIGHT_WHITE << "♫ " << metadata.title;
                    if (metadata.artist)
                        std::cout << cli::color::DIM << " - " << metadata.artist;
                    std::cout << cli::color::RESET << std::endl;
                    dmusicpak_free_metadata(&metadata);
                }

                dmusicpak_free(package);
                std::cout << std::endl;
                cli::wait_for_key("Press Enter to continue to main menu...");
            }
        }
    }

    main_menu();

    return 0;
}
#include <QApplication>
#include <QFile>
#include <filesystem>
#include <cstdio>

#include "MainWindow.h"
#include "Logger.h"
#include "Config.h"

#ifdef _WIN32
#include "HardwareDetect_Win.h"
#else
#include "HardwareDetect_Linux.h"
#endif

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QFile themeFile(":/theme/dark.qss");
    if (themeFile.open(QFile::ReadOnly | QFile::Text)) {
        app.setStyleSheet(QString::fromUtf8(themeFile.readAll()));
    }

    auvio::Config::instance().load();

    const auto logPath = std::filesystem::path(auvio::Config::defaultFilePath()).parent_path() / "auvio.log";
    auvio::Logger::instance().setLogFile(logPath.string());
    auvio::Logger::instance().setMinLevel(auvio::LogLevel::Info);

    std::printf("AUVIO starting up...\n");
    std::fflush(stdout);

    const auto hardware = auvio::HardwareDetector::detect();
    AUVIO_LOG_INFO << "CPU cores: " << hardware.cpuCoreCount;
    std::printf("Hardware detection done.\n");
    std::fflush(stdout);

    try {
        std::printf("Constructing MainWindow...\n");
        std::fflush(stdout);
        auvio::MainWindow window;

        std::printf("MainWindow constructed, calling show()...\n");
        std::fflush(stdout);
        window.show();

        std::printf("Entering event loop.\n");
        std::fflush(stdout);
        return app.exec();
    } catch (const std::exception& ex) {
        std::fprintf(stderr, "FATAL: uncaught exception: %s\n", ex.what());
        return 1;
    } catch (...) {
        std::fprintf(stderr, "FATAL: uncaught non-standard exception\n");
        return 1;
    }
}

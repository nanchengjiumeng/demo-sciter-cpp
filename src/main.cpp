#include "sciter-x.h"
#include "sciter-x-window.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <iostream>
#include <mach-o/dyld.h>

// 获取可执行文件所在目录
std::filesystem::path get_executable_dir()
{
    char path[1024];
    uint32_t size = sizeof(path);
    if (_NSGetExecutablePath(path, &size) == 0)
    {
        return std::filesystem::path(path).parent_path();
    }
    return std::filesystem::current_path();
}

class frame : public sciter::window
{
public:
    // 定义窗口类型：主窗口
    // 使用 SW_MAIN 标志表示这是应用的主窗口
    frame() : window(1 << 7) {} // 1 << 7 = SW_MAIN (128)

    // 这里可以定义 JS 调用的 C++ 函数映射
    BEGIN_FUNCTION_MAP
    END_FUNCTION_MAP
};

int uimain(std::function<int()> run)
{
    std::cerr << "=== uimain started ===" << std::endl;
    std::cerr.flush();

    // 启用 Retina/HiDPI 支持
    std::cerr << "Setting Sciter options..." << std::endl;
    std::cerr.flush();
    SciterSetOption(NULL, SCITER_SET_UX_THEMING, TRUE);

    std::cerr << "Creating frame..." << std::endl;
    std::cerr.flush();
    frame *pwin = new frame();

    // 检查窗口是否创建成功
    std::cerr << "Checking window validity..." << std::endl;
    std::cerr.flush();
    if (!pwin->is_valid())
    {
        std::cerr << "Failed to create Sciter window" << std::endl;
        std::cerr.flush();
        return -1;
    }

    std::cerr << "Window created successfully" << std::endl;
    std::cerr.flush();

    // 获取可执行文件所在目录
    std::filesystem::path exe_dir = get_executable_dir();
    std::cerr << "Executable directory: " << exe_dir << std::endl;
    std::cerr.flush();

    // 加载 UI：从可执行文件所在目录的相对位置查找
    std::filesystem::path ui_file;

    // 方法1：可执行文件目录的父目录 (build -> sciter)
    std::filesystem::path method1 = exe_dir.parent_path() / "ui" / "index.html";

    // 方法2：可执行文件目录下的 ui 子目录 (如果打包在一起)
    std::filesystem::path method2 = exe_dir / "ui" / "index.html";

    // 方法3：绝对路径作为后备
    std::filesystem::path method3 = "/Users/ricardowang/Documents/github/sciter/ui/index.html";

    if (std::filesystem::exists(method1))
    {
        ui_file = method1;
        std::cerr << "Found UI file using method1: " << ui_file << std::endl;
    }
    else if (std::filesystem::exists(method2))
    {
        ui_file = method2;
        std::cerr << "Found UI file using method2: " << ui_file << std::endl;
    }
    else if (std::filesystem::exists(method3))
    {
        ui_file = method3;
        std::cerr << "Found UI file using method3: " << ui_file << std::endl;
    }
    else
    {
        std::cerr << "UI file not found. Tried:" << std::endl;
        std::cerr << "  - " << method1 << std::endl;
        std::cerr << "  - " << method2 << std::endl;
        std::cerr << "  - " << method3 << std::endl;
    }

    // 读取 HTML 文件内容
    if (!ui_file.empty() && std::filesystem::exists(ui_file))
    {
        std::ifstream file(ui_file);
        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string html_content = buffer.str();

        std::cerr << "Loading HTML file, size: " << html_content.length() << " bytes" << std::endl;

        // 加载 HTML 内容
        bool loaded = pwin->load(aux::chars(html_content.c_str(), html_content.length()));
        std::cerr << "HTML load result: " << (loaded ? "success" : "failed") << std::endl;
    }
    else
    {
        // 显示简单的 HTML 作为 fallback
        std::string error_html = "<html><head><title>Sciter App</title></head><body style='background: #f0f0f0; font-family: Arial;'><h1>Welcome to Sciter</h1><p>Failed to load UI file</p></body></html>";
        std::cerr << "Loading fallback HTML" << std::endl;
        pwin->load(aux::chars(error_html.c_str(), error_html.length()));
    }

    std::cerr << "Window setup complete" << std::endl;
    std::cerr.flush();

    // 尝试显示窗口
    try
    {
        std::cerr << "Attempting to show window..." << std::endl;
        std::cerr.flush();
        pwin->expand(false); // false = not maximized, just show
        std::cerr << "Window show succeeded" << std::endl;
        std::cerr.flush();
    }
    catch (const std::exception &e)
    {
        std::cerr << "Window show failed with exception: " << e.what() << std::endl;
        std::cerr.flush();
    }
    catch (...)
    {
        std::cerr << "Window show failed with unknown exception" << std::endl;
        std::cerr.flush();
    }
    std::cerr.flush();

    int result = run(); // 进入消息循环

    std::cerr << "Message loop exited with code: " << result << std::endl;
    std::cerr.flush();

    return result;
}
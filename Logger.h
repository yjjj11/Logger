#pragma once
#include <string>
#include <fstream>


namespace yazi {
namespace utility {
#define debug(format, ...) Logger::instance()->log(Logger::DEBUG,__FILE__,__LINE__,format,##__VA_ARGS__);
#define info(format, ...) Logger::instance()->log(Logger::INFO,__FILE__,__LINE__,format,##__VA_ARGS__);
#define warn(format, ...) Logger::instance()->log(Logger::WARN,__FILE__,__LINE__,format,##__VA_ARGS__);
#define error(format, ...) Logger::instance()->log(Logger::ERROR,__FILE__,__LINE__,format,##__VA_ARGS__);
#define fatal(format, ...) Logger::instance()->log(Logger::FATAL,__FILE__,__LINE__,format,##__VA_ARGS__);
class Logger {
public:
    enum Level { DEBUG = 0, INFO, WARN, ERROR, FATAL, LEVEL_COUNT };
    
    static Logger* instance();  // 添加static关键字
    void open(const std::string& file_name);
    void close();
    void log(Level level, const char* file, int line, const char* format, ...);  // 仅保留声明
    void level(Level level)
    {
	    m_level=level;
    }
    void max(int bytes)
    {
	m_max=bytes;
    }

    void rotate();
private:
    std::string file_name;//日志文档路径
    std::ofstream m_fout;//文件操作符
    static const char* s_level[LEVEL_COUNT];
    Level m_level;//设置当前程序中的日志等级
    Logger();
    ~Logger();
    static Logger* m_instance;//设置单例
    int m_max;
    int m_len;
};

} // namespace utility
} // namespace yazi

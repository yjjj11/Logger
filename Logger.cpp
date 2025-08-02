#include "Logger.h"
#include<stdarg.h>
#include<time.h>
#include<iostream>
#include<cstring>
#include <stdexcept>  // 用于logic_error

using namespace yazi::utility;
using namespace std;

// 修正静态成员数组初始化
const char* Logger::s_level[LEVEL_COUNT] = {
    "DEBUG", "INFO", "WARN", "ERROR", "FATAL"
};

Logger* Logger::m_instance = nullptr;  // 初始化静态实例

Logger::Logger() :m_level(DEBUG),m_max(0),m_len(0){}  // 修正类名拼写错误

Logger::~Logger() {
    close();  // 析构时关闭文件流
}

// 修正类名拼写错误 LoggerL -> Logger
Logger* Logger::instance() {
    if (m_instance == nullptr) {
        m_instance = new Logger();
    }
    return m_instance;
}

void Logger::open(const string& file_name) {
    this->file_name = file_name;  // 修正成员变量名
    m_fout.open(file_name, ios::app);  // 修正函数名 opent -> open
    if (m_fout.fail()) {
        throw logic_error("open file failed: " + file_name);
    }else   cout<<"文件打开成功\n";
    m_fout.seekp(0,ios::end);//将文件中的光标移动到文件末尾
    m_len=m_fout.tellp();//统计光标在文件中的偏移量，两行家在一起就是统计文件的总自字节数


}

// 修正函数名 clode -> close
void Logger::close() {
    if (m_fout.is_open()) {
        m_fout.close();  // 修正成员变量名 m.fout -> m_fout 和函数名 clode -> close
    }
}
void Logger::log(Level level, const char* file, int line, const char* format, ...)
{
    if(m_level>level)//说明要写入的日志等级比我当前文档的等级还要低，不用写入
    {
	    return;
    }

    if (m_fout.fail())
    {
        // 修正异常抛出方式
        throw std::logic_error(std::string("open file failed: ") + file);
    }
    
    time_t now = time(0);
    struct tm* ptn = localtime(&now);
    
    // 变量应在使用前声明
    char timestamp[32];
    memset(timestamp, 0, sizeof(timestamp));
    
    // 修正函数名和参数拼写错误
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", ptn);
    std::cout << timestamp << "\n";  
    
    // 可以添加日志级别、文件名和行号的输出
    // 这里可以添加处理可变参数的逻辑，例如使用va_list处理format参数
    const char* ftm="%s %s %s:%d ";
    int size=snprintf(NULL,0,ftm,timestamp,s_level[level],file,line);
    if(size>0)
    {
	    char* buffer=new char[size+1];
	    snprintf(buffer,size+1,ftm,timestamp,s_level[level],file,line);
	    buffer[size]=0;
	    m_len+=size;
	    m_fout<<buffer;
	    delete buffer;
    }
    va_list arg_ptr;
    va_start(arg_ptr,format);
    size=vsnprintf(NULL,0,format,arg_ptr);
    va_end(arg_ptr);

    if(size>0)
    {
	    char* content =new char[size+1];
	    va_start(arg_ptr,format);
	    vsnprintf(content,size+1,format,arg_ptr);
	    va_end(arg_ptr);
	   // cout<<content<<"\n";
	    m_fout<<content;
	    m_len+=size;
	    delete content;
    }
    m_fout<<"\n";
    m_fout.flush();
    if(m_len>=m_max &&m_max>0)
    {
	rotate();
    }
}
void Logger::rotate() {
	close();
	time_t now=time(0);
	struct tm* ptm=localtime(&now);
	char timestamp[32];
	memset(timestamp,0,sizeof(timestamp));
	strftime(timestamp,sizeof(timestamp),"%Y-%m-%d_%H-%M-%s",ptm);
	string filename=file_name +timestamp;
	if(rename(file_name.c_str(),file_name.c_str())!=0)
	{
		throw logic_error("rename log file failed "+string(strerror(errno)));
	}
	open(filename);
}

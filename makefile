all: libLogger.a libLogger.so main

main: main.cpp Logger.cpp Logger.h
	g++ -o main  main.cpp Logger.cpp

# 修正静态库生成方式
libLogger.a: Logger.h Logger.cpp
	g++ -c Logger.cpp -o Logger.o
	ar rcs libLogger.a Logger.o
	rm -f Logger.o  # 清理临时目标文件

# 修复拼写错误 Loger.h → Logger.h
libLogger.so: Logger.h Logger.cpp
	g++ -fPIC -shared -o libLogger.so Logger.cpp

clean:
	 rm -f libLogger.a libLogger.so main

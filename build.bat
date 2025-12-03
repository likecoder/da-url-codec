@echo off
echo 请确保已安装C++编译器（如Visual Studio或MinGW）
echo 并将编译器添加到系统路径中

echo.
echo 使用Visual Studio编译的命令：
echo cl /EHsc url_codec.cpp test_url_codec.cpp /Fe:test_url_codec.exe

echo.
echo 使用MinGW编译的命令：
echo g++ url_codec.cpp test_url_codec.cpp -o test_url_codec.exe

echo.
echo 运行测试程序：
echo test_url_codec.exe

echo.
echo 按任意键退出...
pause > nul
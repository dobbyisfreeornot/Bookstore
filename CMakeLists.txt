cmake_minimum_required(VERSION 3.16)

# 取名
project(Bookstore)

# 指定C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#定位文件头
include_directories(${PROJECT_SOURCE_DIR}/include)

# 定义一个叫sources的变量，保存所有需要编译的cpp
set(SOURCES
    src/main.cpp
    src/Bookstore.cpp

    # parser
    src/parser/Accountstatement.cpp
    src/parser/Bookstatement.cpp
    src/parser/Financeandlogstatement.cpp
    src/parser/Parser.cpp

    # Manager
    src/manager/Accountmanager.cpp
    src/manager/BookManage.cpp
    src/manager/FinanceManager.cpp
    src/manager/LogManager.cpp

    # Storage
    src/storage/UserStorage.cpp
    src/storage/BookStorage.cpp
    src/storage/FinanceStorage.cpp
    src/storage/LogStorage.cpp
)

# 创建可执行文件
add_executable(Bookstore ${SOURCES})

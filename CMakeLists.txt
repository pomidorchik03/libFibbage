cmake_minimum_required(VERSION 3.10.0)
project(Fibbage VERSION 0.1.0 LANGUAGES C CXX)

include_directories(header)

add_library(Fibbage SHARED
        src/GameSession.cpp 
        src/Player.cpp 
        src/Submission.cpp 
        src/DataBaseManager.cpp
        src/QuestionManager.cpp
        src/Question.cpp
        src/sqlite3.c
)

target_include_directories(Fibbage PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(main 
        main.cpp 
        src/GameSession.cpp 
        src/Player.cpp 
        src/Submission.cpp 
        src/DataBaseManager.cpp
        src/QuestionManager.cpp
        src/Question.cpp
        src/sqlite3.c
)

include(CTest)
enable_testing()


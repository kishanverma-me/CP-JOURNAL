cmake_minimum_required(VERSION 3.16)
project(CPJournal LANGUAGES CXX)
add_executable(cp_journal
    main.cpp
)
target_include_directories(cp_journal PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/includes"
)

target_compile_features(cp_journal PRIVATE cxx_std_11)

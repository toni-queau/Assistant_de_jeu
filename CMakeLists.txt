cmake_minimum_required(VERSION 3.20)
project(assistant_jeu VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

option(ASSISTANT_JEU_ENABLE_DEBUG "Enable debug mode" ON)
option(ASSISTANT_JEU_RECURSIVE "Enable recursive mode" OFF)


message(STATUS "PARAMETRAGE DE ASSISTANT_JEU")
message(STATUS "ASSISTANT_JEU_ENABLE_DEBUG = ${ASSISTANT_JEU_ENABLE_DEBUG}")
message(STATUS "ASSISTANT_JEU_RECURSIVE = ${ASSISTANT_JEU_RECURSIVE}")

include(GNUInstallDirs)
include(FetchContent)

## GESTION DES SOURCES DU PROJET ##

file(GLOB_RECURSE HEADERS
	CONFIGURE_DEPENDS
	"include/*.h"
	"include/*.hh"
	"include/*.hpp"
	"include/*.hxx"
)
file(GLOB_RECURSE SOURCES
	CONFIGURE_DEPENDS
	"src/*.c"
	"src/*.cc"
	"src/*.cpp"
	"src/*.cxx"
)

## DEFINITION DES ELEMENTS DU PROJET ##

add_executable(assistant_jeu ${HEADERS} ${SOURCES})

add_executable(up::assistant_jeu ALIAS assistant_jeu)

target_include_directories(assistant_jeu PRIVATE include)

## SQLITE ##
find_package(SQLite3 QUIET)
if (NOT SQLite3_FOUND)
	message(STATUS "SQLite3 not found, downloading...")
	FetchContent_Declare(
		sqlite3
		URL https://www.sqlite.org/2026/sqlite-amalgamation-3540100.zip
		DOWNLOAD_EXTRACT_TIMESTAMP TRUE
	)
	FetchContent_MakeAvailable(sqlite3)
	
	add_library(sqlite3 STATIC "${sqlite3_SOURCE_DIR}/sqlite3.c")
	target_include_directories(sqlite3 PUBLIC "${sqlite3_SOURCE_DIR}")
	
	find_package(Threads REQUIRED)
	target_link_libraries(sqlite3 PRIVATE Threads::Threads ${CMAKE_DL_LIBS})
	
	add_library(SQLite::SQLite3 ALIAS sqlite3)
	message(STATUS "SQLite3 fetched with success.")
else()
	message(STATUS "SQLite3 found")
endif()
target_link_libraries(assistant_jeu PRIVATE SQLite::SQLite3)



## ACTIVATION DES TESTS ##



enable_testing()

find_package(GTest QUIET)
if (NOT GTest_FOUND)
	message(STATUS "Google Test not found, downloading...")
	if (WIN32)
		set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /MT")
		set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /MTd")
	endif()
	include(FetchContent)
	FetchContent_Declare(
		googletest
		GIT_REPOSITORY https://github.com/google/googletest.git
		GIT_TAG v1.14.0
	)
	FetchContent_MakeAvailable(googletest)
	message(STATUS "Google Test fetched with success.")
else()
	message(STATUS "Google Test found")
endif()

## COMPILATION DES TESTS ##
set(TEST_SOURCES ${SOURCES})

list(REMOVE_ITEM TEST_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.c")

add_executable(tests_assistant tests/tests.cpp ${HEADERS} ${TEST_SOURCES})
target_include_directories(tests_assistant PRIVATE include)
target_link_libraries(tests_assistant PRIVATE GTest::gtest GTest::gtest_main)
target_link_libraries(tests_assistant PRIVATE GTest::gtest GTest::gtest_main SQLite::SQLite3)
## PREPARATION DU RUNNER ##

include(GoogleTest)
gtest_discover_tests(tests_assistant)





		




























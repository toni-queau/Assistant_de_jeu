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

## GESTION DES SOURCES DU PROJET ##

file(GLOB_RECURSE HEADERS
	"include/*.h"
	"include/*.hh"
	"include/*.hpp"
	"include/*.hxx"
	CONFIGURE_DEPENDS
)
file(GLOB_RECURSE SOURCES
	"src/*.c"
	"src/*.cc"
	"src/*.cpp"
	"src/*.cxx"
	CONFIGURE_DEPENDS
)

## DEFINITION DES ELEMENTS DU PROJET ##

add_executable(monprojet ${HEADERS} ${SOURCES})

add_executable(up::assistant_jeu ALIAS assistant_jeu)

target_include_directories(assistant_jeu PRIVATE include)

#############A RAJOUTER QUAND SQL SERA PRET######################
#############find_package(SQLite3 REQUIRED)######################
##target_link_librairies(assistant_jeu PRIVATE SQLite::SQLite3)##
#################################################################


## ACTIVATION DES TESTS ##

enable_testing()

find_package(GTest QUIET)
if (NOT GTest_FOUND)
	message(STATUS "Google Test not found, downloading…")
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

add_executable(tests_assistant tests/test_main.cpp ${HEADRES} ${SOURCES} ${OTHER_SOURCES})
target_include_directories(tests_assistant PRIVATE include)
target_link_libraries(tests_assistant PRIVATE GTest::gtest GTest::gtest_main)

## PREPARATION DU RUNNER ##

include(GoogleTest)
gtest_discover_tests(tests_assistant)





		




























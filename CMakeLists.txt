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




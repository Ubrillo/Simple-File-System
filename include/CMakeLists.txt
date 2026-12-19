#add_library(filemanager)
#
#target_sources(filemanager
#        PRIVATE
#        ../src/file_manager.cpp
#        ../src/folder.cpp
#        ../src/shell.cpp
#
#        PUBLIC
#            FILE_SET HEADERS
#            #BASE_DIRS
#             #   filemanger/filemanager
#            FILES
#                file_manager.h
#                folder.h
#                node.h
#                file.h
#                file_system.h
#                shell.h
#)
#
#
##target_compile_options(filemanager PRIVATE -Wall -Wextra)
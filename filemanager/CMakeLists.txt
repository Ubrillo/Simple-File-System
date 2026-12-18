add_library(filemanager)

target_sources(filemanager
        PRIVATE
            file_manager.cpp
            folder.cpp

        PUBLIC
            FILE_SET HEADERS
            #BASE_DIRS
             #   filemanger/filemanager
            FILES
                file_manager.h
                folder.h
                node.h
                file.h
                file_system.h
)


#target_compile_options(filemanager PRIVATE -Wall -Wextra)
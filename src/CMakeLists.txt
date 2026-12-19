add_executable(filesystem)

target_sources(filesystem
      PRIVATE
        shell.cpp
        folder.cpp
        file_manager.cpp
)

#target_link_libraries(filesystem
#    PRIVATE
#        filemanager
#)
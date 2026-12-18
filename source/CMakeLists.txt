add_executable(filesystem)

target_sources(filesystem
      PRIVATE
        shell.cpp
)

target_link_libraries(filesystem
    PRIVATE
        filemanager
)
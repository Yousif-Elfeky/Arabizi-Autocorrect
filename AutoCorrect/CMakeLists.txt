add_library(AutoCorrect STATIC)
# get the files for the lib
file(GLOB_RECURSE AUTOCORRECT_SOURCES CONFIGURE_DEPENDS
    src/*.cpp
    include/*.hpp
)
target_sources(AutoCorrect PRIVATE
    ${AUTOCORRECT_SOURCES}
)
target_include_directories(AutoCorrect 
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_link_libraries(AutoCorrect PRIVATE
    HashTable
)
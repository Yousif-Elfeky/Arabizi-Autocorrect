add_library(HashTable STATIC)
# get the files for the lib
file(GLOB_RECURSE HASHTABLE_SOURCES CONFIGURE_DEPENDS
    src/*.cpp
    include/*.hpp
)
target_sources(HashTable PRIVATE
    ${HASHTABLE_SOURCES}
)
target_include_directories(HashTable PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
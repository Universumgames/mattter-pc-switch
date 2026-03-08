FILE(GLOB_RECURSE app_sources ${COMPONENT_DIR}/src/*.*)

idf_component_register(SRCS ${app_sources}
                       REQUIRES mbedtls
                        INCLUDE_DIRS "src")
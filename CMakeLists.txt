cmake_minimum_required(VERSION 3.31)
project(Project C)

set(CMAKE_C_STANDARD 23)

add_executable(Project aes.c
        aes_source.c
        tea_source.c
        rsa_source.c
        crypt_source.c)

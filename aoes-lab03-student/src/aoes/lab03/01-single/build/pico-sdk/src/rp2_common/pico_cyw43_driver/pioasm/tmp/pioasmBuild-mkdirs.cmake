# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/embedded/pico-sdk/tools/pioasm"
  "/home/embedded/aoes-lab03-student/aoes-lab03-student/src/aoes/lab03/01-single/build/pioasm"
  "/home/embedded/aoes-lab03-student/aoes-lab03-student/src/aoes/lab03/01-single/build/pioasm-install"
  "/home/embedded/aoes-lab03-student/aoes-lab03-student/src/aoes/lab03/01-single/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/tmp"
  "/home/embedded/aoes-lab03-student/aoes-lab03-student/src/aoes/lab03/01-single/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/pioasmBuild-stamp"
  "/home/embedded/aoes-lab03-student/aoes-lab03-student/src/aoes/lab03/01-single/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src"
  "/home/embedded/aoes-lab03-student/aoes-lab03-student/src/aoes/lab03/01-single/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/pioasmBuild-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/embedded/aoes-lab03-student/aoes-lab03-student/src/aoes/lab03/01-single/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/pioasmBuild-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/embedded/aoes-lab03-student/aoes-lab03-student/src/aoes/lab03/01-single/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/pioasmBuild-stamp${cfgdir}") # cfgdir has leading slash
endif()

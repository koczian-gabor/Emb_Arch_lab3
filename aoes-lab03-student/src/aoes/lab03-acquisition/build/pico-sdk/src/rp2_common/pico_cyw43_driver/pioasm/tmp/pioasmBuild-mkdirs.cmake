# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/embedded/pico-sdk/tools/pioasm"
  "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/pioasm"
  "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/pioasm-install"
  "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/tmp"
  "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/pioasmBuild-stamp"
  "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src"
  "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/pioasmBuild-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/pioasmBuild-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/pioasmBuild-stamp${cfgdir}") # cfgdir has leading slash
endif()

# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/_deps/picotool-src/enc_bootloader"
  "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/_deps/picotool-build/enc_bootloader"
  "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/_deps/picotool-build/enc_bootloader"
  "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/_deps/picotool-build/enc_bootloader/tmp"
  "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/_deps/picotool-build/enc_bootloader/src/enc_bootloader-stamp"
  "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/_deps/picotool-build/enc_bootloader/src"
  "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/_deps/picotool-build/enc_bootloader/src/enc_bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/_deps/picotool-build/enc_bootloader/src/enc_bootloader-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/embedded/Emb_Arch_lab3/aoes-lab03-student/src/aoes/lab03-acquisition/build/_deps/picotool-build/enc_bootloader/src/enc_bootloader-stamp${cfgdir}") # cfgdir has leading slash
endif()

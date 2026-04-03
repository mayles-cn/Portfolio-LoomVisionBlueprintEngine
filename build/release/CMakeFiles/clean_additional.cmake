# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  "3rdparty\\nodeeditor\\CMakeFiles\\QtNodes_autogen.dir\\AutogenUsed.txt"
  "3rdparty\\nodeeditor\\CMakeFiles\\QtNodes_autogen.dir\\ParseCache.txt"
  "3rdparty\\nodeeditor\\QtNodes_autogen"
  "CMakeFiles\\ComputerVisionBlueprint_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\ComputerVisionBlueprint_autogen.dir\\ParseCache.txt"
  "ComputerVisionBlueprint_autogen"
  )
endif()

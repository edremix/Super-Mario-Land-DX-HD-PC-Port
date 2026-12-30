if(NOT DEFINED ENV{SML_FEATURE_ROOT} OR "$ENV{SML_FEATURE_ROOT}" STREQUAL "")
  message(FATAL_ERROR "Set SML_FEATURE_ROOT to this repository's achievements/source/features folder.")
endif()
include("$ENV{SML_FEATURE_ROOT}/features.cmake")

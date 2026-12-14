# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file LICENSE.rst or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "/Users/shibori/Downloads/Codage/Projet_Snake/build/_deps/terminal_ctrl-src")
  file(MAKE_DIRECTORY "/Users/shibori/Downloads/Codage/Projet_Snake/build/_deps/terminal_ctrl-src")
endif()
file(MAKE_DIRECTORY
  "/Users/shibori/Downloads/Codage/Projet_Snake/build/_deps/terminal_ctrl-build"
  "/Users/shibori/Downloads/Codage/Projet_Snake/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix"
  "/Users/shibori/Downloads/Codage/Projet_Snake/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/tmp"
  "/Users/shibori/Downloads/Codage/Projet_Snake/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src/terminal_ctrl-populate-stamp"
  "/Users/shibori/Downloads/Codage/Projet_Snake/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src"
  "/Users/shibori/Downloads/Codage/Projet_Snake/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src/terminal_ctrl-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/Users/shibori/Downloads/Codage/Projet_Snake/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src/terminal_ctrl-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/Users/shibori/Downloads/Codage/Projet_Snake/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src/terminal_ctrl-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()

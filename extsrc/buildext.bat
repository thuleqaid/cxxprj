@echo off
if "%ROOT_PATH%"=="" goto :error
set mkdocs2mdbook=tools\mkdocs2mdbook\mkdocs2mdbook.exe

set srcpath=extsrc\header\stb-master
if exist %srcpath% (
  if not exist "%ROOT_PATH%\include\stb" mkdir "%ROOT_PATH%\include\stb"
  copy /Y "%srcpath%\stb_*.*" "%ROOT_PATH%\include\stb\"
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\header\cxxopts-3.3.1
if exist %srcpath% (
  if not exist "%ROOT_PATH%\include\cxxopts" mkdir "%ROOT_PATH%\include\cxxopts"
  if not exist "%ROOT_PATH%\doc" mkdir "%ROOT_PATH%\doc"
  xcopy /S /I /Y "%srcpath%\include\*.hpp" "%ROOT_PATH%\include\cxxopts\"
  copy /Y "%srcpath%\README.md" "%ROOT_PATH%\doc\cxxopts.md"
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\header\fff-1.1
if exist %srcpath% (
  if not exist "%ROOT_PATH%\include\fff" mkdir "%ROOT_PATH%\include\fff"
  if not exist "%ROOT_PATH%\doc" mkdir "%ROOT_PATH%\doc"
  copy /Y "%srcpath%\fff.h" "%ROOT_PATH%\include\fff\fff.h"
  copy /Y "%srcpath%\README.md" "%ROOT_PATH%\doc\fff.md"
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\header\tinyfsm-0.3.3
if exist %srcpath% (
  if not exist "%ROOT_PATH%\include\tinyfsm" mkdir "%ROOT_PATH%\include\tinyfsm"
  if not exist "%ROOT_PATH%\doc\tinyfsm" mkdir "%ROOT_PATH%\doc\tinyfsm"
  copy /Y "%srcpath%\include\tinyfsm.hpp" "%ROOT_PATH%\include\tinyfsm\tinyfsm.hpp"
  xcopy /S /I /Y "%srcpath%\doc\*" "%ROOT_PATH%\doc\tinyfsm\"
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\header\spdlog-1.17.0
if exist %srcpath% (
  if not exist "%ROOT_PATH%\include\spdlog" mkdir "%ROOT_PATH%\include\spdlog"
  if not exist "%ROOT_PATH%\doc" mkdir "%ROOT_PATH%\doc"
  xcopy /S /I /Y "%srcpath%\include\spdlog\*" "%ROOT_PATH%\include\spdlog\"
  copy /Y "%srcpath%\README.md" "%ROOT_PATH%\doc\spdlog.md"
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\header\doctest-2.5.3
if exist %srcpath% (
  if not exist "%ROOT_PATH%\doc\doctest" mkdir "%ROOT_PATH%\doc\doctest"
  xcopy /S /I /Y "%srcpath%\doc\markdown\*" "%ROOT_PATH%\doc\doctest\"
  xcopy /S /I /Y "%srcpath%\doctest\extensions" "%ROOT_PATH%\include\doctest\extensions"
  copy /Y "%srcpath%\doctest\*.h" "%ROOT_PATH%\include\doctest\"
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\header\fkYAML-0.5.0
if exist %srcpath% (
  xcopy /S /I /Y "%srcpath%\single_include\fkYAML" "%ROOT_PATH%\include\fkYAML"
  if not exist %mkdocs2mdbook% (
    call tools\mkdocs2mdbook\build_mkdocs2mdbook.bat
  )
  if exist %mkdocs2mdbook% (
    %mkdocs2mdbook% -i %srcpath%\docs -o %srcpath%\mdbook -a
    pushd %cd%
    cd %srcpath%\mdbook
    mdbook build
    popd
    xcopy /S /I /Y "%srcpath%\mdbook\book" "%ROOT_PATH%\doc\fkYAML"
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\header\json-3.12.0
if exist %srcpath% (
  if not exist "%ROOT_PATH%\include\nlohmann" mkdir "%ROOT_PATH%\include\nlohmann"
  xcopy /S /I /Y "%srcpath%\single_include\nlohmann\*.hpp" "%ROOT_PATH%\include\nlohmann\"
  if not exist %mkdocs2mdbook% (
    call tools\mkdocs2mdbook\build_mkdocs2mdbook.bat
  )
  if exist %mkdocs2mdbook% (
    %mkdocs2mdbook% -i %srcpath%\docs\mkdocs -o %srcpath%\docs\mdbook -a
    pushd %cd%
    cd %srcpath%\docs\mdbook
    mdbook build
    popd
    xcopy /S /I /Y "%srcpath%\docs\mdbook\book" "%ROOT_PATH%\doc\nlohmann"
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\header\inja-3.5.0
if exist %srcpath% (
  pushd %CD%
  cd "%srcpath%\doc"
  doxygen
  popd
  xcopy /S /I /Y "%srcpath%\doc\html" "%ROOT_PATH%\doc\inja"
  if not exist "%ROOT_PATH%\include\inja" mkdir "%ROOT_PATH%\include\inja"
  copy /Y "%srcpath%\single_include\inja\inja.hpp" "%ROOT_PATH%\include\inja\inja.hpp"
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\header\CRCpp-release-1.2.3.0
if exist %srcpath% (
  if not exist "%ROOT_PATH%\include\CRC" mkdir "%ROOT_PATH%\include\CRC"
  copy /Y "%srcpath%\inc\*.h" "%ROOT_PATH%\include\CRC\"
  mkdir build-CRCpp
  cd build-CRCpp
  cmake -G "MinGW Makefiles" -DBUILD_DOC=ON -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="%ROOT_PATH%" ..\%srcpath%
  mingw32-make doxygen
  if %errorlevel%==0 (
    cd ..
    rmdir /S /Q build-CRCpp
    xcopy /S /I /Y "%srcpath%\doxygen\html" "%ROOT_PATH%\doc\CRC"
  ) else (
    cd ..
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\nng-2.1.0
if exist %srcpath% (
  mkdir build-nng
  cd build-nng
  cmake -G "MinGW Makefiles" -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="%ROOT_PATH_ARCH%" ..\%srcpath%
  mingw32-make install -j %JobCount%
  if %errorlevel%==0 (
    cd ..
    sed -i "/^\[preprocessor\.indexing\]/a optional = true" %srcpath%\docs\book.toml
    mdbook build %srcpath%\docs
    if not exist "%ROOT_PATH_ARCH%\doc\nng" mkdir "%ROOT_PATH_ARCH%\doc\nng"
    xcopy /S /I /Y "%srcpath%\docs\book\*" "%ROOT_PATH_ARCH%\doc\nng\"
    rmdir /S /Q build-nng
  ) else (
    cd ..
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\zlib-1.3.2
if exist %srcpath% (
  mkdir build-zlib
  cd build-zlib
  cmake -G "MinGW Makefiles" -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="%ROOT_PATH_ARCH%" ..\%srcpath%
  mingw32-make install -j %JobCount%
  if %errorlevel%==0 (
    cd ..
    rmdir /S /Q build-zlib
  ) else (
    cd ..
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)
set srcpath=extsrc\abseil-cpp-20250512.1
if exist %srcpath% (
  mkdir build-abseil
  cd build-abseil
  cmake -G "MinGW Makefiles" -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="%ROOT_PATH_ARCH%" ..\%srcpath%
  mingw32-make install -j %JobCount%
  if %errorlevel%==0 (
    cd ..
    rmdir /S /Q build-abseil
  ) else (
    cd ..
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)
set srcpath=extsrc\protobuf-36.2
if exist %srcpath% (
  mkdir build-protobuf
  cd build-protobuf
  rem cmake -G "MinGW Makefiles" -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -DCMAKE_BUILD_TYPE=Release -Dprotobuf_WITH_ZLIB=OFF -DCMAKE_INSTALL_PREFIX="%ROOT_PATH_ARCH%" -DCMAKE_PREFIX_PATH="%ROOT_PATH_ARCH%" ..\%srcpath%
  cmake -G "MinGW Makefiles" -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -DCMAKE_BUILD_TYPE=Release -Dprotobuf_WITH_ZLIB=ON -DCMAKE_INSTALL_PREFIX="%ROOT_PATH_ARCH%" -DCMAKE_PREFIX_PATH="%ROOT_PATH_ARCH%" ..\%srcpath%
  mingw32-make install -j %JobCount%
  if %errorlevel%==0 (
    cd ..
    rmdir /S /Q build-protobuf
  ) else (
    cd ..
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\libpng-1.6.59
if exist %srcpath% (
  mkdir build-libpng
  cd build-libpng
  cmake -G "MinGW Makefiles" -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="%ROOT_PATH_ARCH%" -DCMAKE_PREFIX_PATH="%ROOT_PATH_ARCH%" ..\%srcpath%
  mingw32-make install -j %JobCount%
  if %errorlevel%==0 (
    cd ..
    rmdir /S /Q build-libpng
  ) else (
    cd ..
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)
set srcpath=extsrc\freetype-2.15.0
if exist %srcpath% (
  mkdir build-freetype
  cd build-freetype
  rem cmake -G "MinGW Makefiles" -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -D FT_REQUIRE_ZLIB=TRUE -D FT_DISABLE_BZIP2=TRUE -D FT_REQUIRE_PNG=TRUE -D FT_DISABLE_HARFBUZZ=TRUE -D FT_DISABLE_BROTLI=TRUE -D FT_DISABLE_HVF=TRUE -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="%ROOT_PATH_ARCH%" -DCMAKE_PREFIX_PATH="%ROOT_PATH_ARCH%" ..\%srcpath%
  cmake -G "MinGW Makefiles" -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -D FT_DISABLE_ZLIB=TRUE -D FT_DISABLE_BZIP2=TRUE -D FT_DISABLE_PNG=TRUE -D FT_DISABLE_HARFBUZZ=TRUE -D FT_DISABLE_BROTLI=TRUE -D FT_DISABLE_HVF=TRUE -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="%ROOT_PATH_ARCH%" -DCMAKE_PREFIX_PATH="%ROOT_PATH_ARCH%" ..\%srcpath%
  mingw32-make install -j %JobCount%
  if %errorlevel%==0 (
    cd ..
    xcopy /S /I /Y "%srcpath%/docs/reference" "%ROOT_PATH_ARCH%/doc/freetype"
    rmdir /S /Q build-freetype
  ) else (
    cd ..
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\googletest-1.17.0
if exist %srcpath% (
  mkdir build-gtest
  cd build-gtest
  cmake -G "MinGW Makefiles" -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="%ROOT_PATH_ARCH%" ..\%srcpath%
  mingw32-make install -j %JobCount%
  if %errorlevel%==0 (
    cd ..
  if not exist "%ROOT_PATH_ARCH%\doc\gtest&gmock" mkdir "%ROOT_PATH_ARCH%\doc\gtest&gmock"
  xcopy /S /I /Y "%srcpath%\docs\*" "%ROOT_PATH_ARCH%\doc\gtest&gmock\"
    rmdir /S /Q build-gtest
  ) else (
    cd ..
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\uchardet-0.0.8
if exist %srcpath% (
  mkdir build-uchardet
  sed -i "s/^cmake_minimum_required.*/cmake_minimum_required(VERSION 4.0)/" %srcpath%\CMakeLists.txt
  cd build-uchardet
  cmake -G "MinGW Makefiles" -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="%ROOT_PATH_ARCH%" ..\%srcpath%
  mingw32-make install -j %JobCount%
  if %errorlevel%==0 (
    cd ..
    rmdir /S /Q build-uchardet
  ) else (
    cd ..
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)
set srcpath=extsrc\mbedtls-4.2.0
if exist %srcpath% (
  mkdir build-mbedtls
  cd build-mbedtls
  cmake -G "MinGW Makefiles" -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="%ROOT_PATH_ARCH%" ..\%srcpath%
  mingw32-make install -j %JobCount%
  cmake --build . --target mbedtls-apidoc
  if %errorlevel%==0 (
    cd ..
    if not exist "%ROOT_PATH_ARCH%\doc\mbedtls" mkdir "%ROOT_PATH_ARCH%\doc\mbedtls"
    xcopy /S /I /Y "%srcpath%\apidoc\*" "%ROOT_PATH_ARCH%\doc\mbedtls\"
    rmdir /S /Q build-mbedtls
  ) else (
    cd ..
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)
set srcpath=extsrc\vector_blf-2.4.2
if exist %srcpath% (
  mkdir build-vector_blf
  cd build-vector_blf
  cmake -G "MinGW Makefiles" -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="%ROOT_PATH_ARCH%" -DCMAKE_PREFIX_PATH="%ROOT_PATH_ARCH%" ..\%srcpath%
  mingw32-make install -j %JobCount%
  if %errorlevel%==0 (
    cd ..
    rmdir /S /Q build-vector_blf
  ) else (
    cd ..
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\SDL3-3.4.20
if exist %srcpath% (
  mkdir build-sdl3
  cd build-sdl3
  cmake -G "MinGW Makefiles" -DSDL_TEST_LIBRARY=OFF -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="%ROOT_PATH_ARCH%" -DCMAKE_PREFIX_PATH="%ROOT_PATH_ARCH%" ..\%srcpath%
  mingw32-make install -j %JobCount%
  if %errorlevel%==0 (
    cd ..
    pushd %CD%
    cd "%srcpath%\docs"
    doxygen
    popd
    xcopy /S /I /Y "%srcpath%\docs\output\html" "%ROOT_PATH_ARCH%\doc\SDL3"
    rmdir /S /Q build-sdl3
  ) else (
    cd ..
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\SDL3_image-3.4.8
if exist %srcpath% (
  mkdir build-sdl3_image
  cd build-sdl3_image
  cmake -G "MinGW Makefiles" -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="%ROOT_PATH_ARCH%" -DCMAKE_PREFIX_PATH="%ROOT_PATH_ARCH%" ..\%srcpath%
  mingw32-make install -j %JobCount%
  if %errorlevel%==0 (
    cd ..
    rmdir /S /Q build-sdl3_image
  ) else (
    cd ..
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\nativefiledialog-extended-1.4.1
if exist %srcpath% (
  mkdir build-nfd
  cd build-nfd
  cmake -G "MinGW Makefiles" -DNFD_BUILD_TESTS=OFF -DNFD_BUILD_SDL2_TESTS=OFF -DNFD_BUILD_SDL3_TESTS=OFF -DNFD_BUILD_GLFW3_TESTS=OFF -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="%ROOT_PATH_ARCH%" ..\%srcpath%
  mingw32-make install -j %JobCount%
  if %errorlevel%==0 (
    cd ..
    copy /Y "%srcpath%\README.md" "%ROOT_PATH_ARCH%\doc\nfd.md"
    rmdir /S /Q build-nfd
  ) else (
    cd ..
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

set srcpath=extsrc\opencv-5.1.0
if exist %srcpath% (
  mkdir build-opencv
  cd build-opencv
  cmake -DCMAKE_C_FLAGS=-fPIC -DCMAKE_CXX_FLAGS=-fPIC -DCMAKE_CXX_STANDARD=17 -DCMAKE_BUILD_TYPE=Release -DOPENCV_DOWNLOAD_PATH=..\%srcpath%_download -DBUILD_SHARED_LIBS=ON -DBUILD_DOCS=OFF -DBUILD_TESTS=OFF -DBUILD_PERF_TESTS=OFF -DBUILD_EXAMPLES=OFF -DBUILD_opencv_apps=OFF -DENABLE_PYLINT=OFF -DENABLE_FLAKE8=OFF -DBUILD_JAVA=OFF -DBUILD_FAT_JAVA_LIB=OFF -DBUILD_opencv_python3=OFF -DBUILD_ANDROID_SERVICE=OFF -DBUILD_ANDROID_PROJECTS=OFF -DBUILD_ANDROID_EXAMPLES=OFF -DBUILD_OBJC=OFF -DBUILD_KOTLIN_EXTENSIONS=OFF -DCMAKE_INSTALL_PREFIX="%ROOT_PATH_ARCH%" ..\%srcpath%
  cmake --build . --target install
  if %errorlevel%==0 (
    cd ..
    rmdir /S /Q build-opencv
  ) else (
    cd ..
  )
) else (
  echo %ERROR_COLOR%Not found: %srcpath%%NORMAL_COLOR%
)

goto :done
:error
set ERROR_COLOR=[31;47m
set NORMAL_COLOR=[0m
echo %ERROR_COLOR%Should be called by buildext_xnn.bat%NORMAL_COLOR%
:done

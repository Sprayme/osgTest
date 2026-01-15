@echo off

set BUILD_OPT=

if "%1" == "" (
	echo "default build.."
) else if "%1" == "build" (
	BUILD_OPT="build"
	echo "just build.."
) else if "%1" == "install" (
	BUILD_OPT="install"
	echo "install"
) else (
	echo "cmd is not build or install"
	exit
)

if "%BUILD_OPT%"=="" (
	rd /s /q build_x64
	rd /s /q %INSTALL_DIR%
	mkdir build_x64 && cd build_x64 
	D:/cmake/bin/cmake -G "Visual Studio 16 2019" -A x64 -DCMAKE_INSTALL_PREFIX=%INSTALL_DIR% -DCOPY_QT_DEPLOY=ON ..
	D:/cmake/bin/cmake --build . --target install
	D:/cmake/bin/cmake --build . --config Release --target install
) else if"%BUILD_OPT%"=="build" (
	cd build_x64 
	D:/cmake/bin/cmake -G "Visual Studio 16 2019" -A x64 -DCMAKE_INSTALL_PREFIX=%INSTALL_DIR% -DCOPY_QT_DEPLOY=ON ..
	D:/cmake/bin/cmake --build . --target install
	D:/cmake/bin/cmake --build . --config Release --target install
) else if"%BUILD_OPT%"=="install" (
	cd build_x64 
	D:/cmake/bin/cmake -G "Visual Studio 16 2019" -A x64 -DCMAKE_INSTALL_PREFIX=%INSTALL_DIR% -DCOPY_QT_DEPLOY=ON ..
	D:/cmake/bin/cmake --build . --target install
	D:/cmake/bin/cmake --build . --config Release --target install
) else (
	echo "cmd is not build or install"
	exit
)

cd..
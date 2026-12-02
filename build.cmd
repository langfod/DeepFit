
call"C:\Program Files\Microsoft Visual Studio\18\Professional\VC\Auxiliary\Build\vcvars64.bat"
cmake -S . --preset=release-msvc --fresh
cmake --build --preset release-msvc 
# Title: Compile in FAR Manager
# Task: Build the active file with local I/O and a larger stack on Windows.

g++ --std=c++17 !.! -DLOCAL -O2 -Wall -Wl,--stack=67108864 -o !.exe

-D_GLIBCXX_DEBUG
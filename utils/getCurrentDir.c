#include <stdio.h>
#include <string.h>
#include <utils/getCurrentDir.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

int
getCurrentDir(char *path, const long unsigned int BUFFERSIZE)
{
#ifdef _WIN32
	if (GetCurrentDirectoryA(BUFFERSIZE, path) != 0) {
		return 0;
	}
	return 1;
#else
	if (!getcwd(path, BUFFERSIZE)) {
		return 1;
	}
	return 0;
#endif
	return 0;
}

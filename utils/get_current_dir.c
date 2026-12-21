#include <utils/get_current_dir.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

int
get_current_dir(char *path, const long unsigned int buffer_size)
{
#ifdef _WIN32
	if (GetCurrentDirectoryA(buffer_size, path) != 0) {
		return 0;
	}
	return 1;
#else
	if (!getcwd(path, buffer_size)) {
		return 1;
	}
	return 0;
#endif
	return 0;
}

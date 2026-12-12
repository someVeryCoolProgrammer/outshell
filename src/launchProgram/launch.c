#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <stdlib.h>
#endif

#include <launchProgram/launch.h>

bool
launch(int argc, char **argv)
{
#ifdef _WIN32
	STARTUPINFO startUpInfo;
	PROCESS_INFORMATION processInfo;

	ZeroMemory(&startUpInfo, sizeof(startUpInfo));
	startUpInfo.cb = sizeof(startUpInfo);
	ZeroMemory(&processInfo, sizeof(processInfo));

	if (argc == 0) {
		return false;
	}

	if (CreateProcessA(NULL, argv[0], NULL, NULL, false, 0, NULL, NULL,
			   &startUpInfo, &processInfo) != 0) {

		WaitForSingleObject(processInfo.hProcess, INFINITE);
		CloseHandle(processInfo.hProcess);
		CloseHandle(processInfo.hThread);

		if (WaitForSingleObject(processInfo.hProcess, 0) != 0) {
			return true;
		}
	} else {
		return false;
	}
#else
	fprintf(
	    stderr,
	    "outshell cannot launch apps if you are on unix based operating "
	    "systems.\n");

	return false;
#endif
	return 0;
}

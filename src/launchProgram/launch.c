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
	/* Returns:
	 *	A boolean value based on if the program was able to launch.
	 *	true  = Was able to launch.
	 *	false = Was not about to launch.
	 * */

#ifdef _WIN32
	STARTUPINFO si;
	PROCESS_INFORMATION pi;

	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	ZeroMemory(&pi, sizeof(pi));

	if (argc == 0) {
		return false;
	}

	if (CreateProcess(NULL, argv[0], NULL, NULL, false, 0, NULL, NULL, &si,
			  &pi)) {
		return true;
	} else {
		fprintf(stderr, "\033[31mFailed to launch program. Try restarting outshell.\033[0m\n");	

		return false;	
	}

	WaitForSingleObject(pi.hProcess, 0);
	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);
#else
	fprintf(stderr, "outshell cannot launch apps if you are on unix based operating "
	       "systems.\n");
	return false;
#endif
	return 0;
}

#pragma once
#include "myThread.h"
#include "mySocket.h"

DWORD WINAPI clientHandleThreadForApplication(LPVOID threadInfo); 
#define MINUTES 1000 * 60 


class CApplication : public myThread
{


public:

	string   mBinary;
	myTcpSocket* pclientConnection;
	STARTUPINFO			sInfo;
	PROCESS_INFORMATION piProcInfo;
	long mWait;								// wait for application to complete it task in minutes 


	void execute();
	CApplication(string  binary, myTcpSocket* clientConnection, LPTHREAD_START_ROUTINE pThreadFunc,
		LPVOID pThreadFuncParameter = NULL,  DWORD exeFlags = 0, DWORD sSize = 0, BOOL inheritable = FALSE,long mWait=60);

	virtual ~CApplication();
};



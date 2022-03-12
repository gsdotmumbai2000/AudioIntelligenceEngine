#include "stdafx.h"
#include "Application.h"
#include "myThreadArgument.h"
#include <iostream>
#include "myLog.h"


class myLog;
extern myLog winLog;


DWORD WINAPI clientHandleThreadForApplication(LPVOID threadInfo)
{

	//----------------------------------------------------------------------------------------------

	CApplication *pApplication = (CApplication *)threadInfo;

	//memset(&(pApplication->piProcInfo), NULL, sizeof(&(pApplication->piProcInfo)));
	//memset(&(pApplication->sInfo), NULL, sizeof(&(pApplication->sInfo)));

	//pApplication->sInfo.cb = sizeof(STARTUPINFO);
	//pApplication->sInfo.lpDesktop = "winsta0\\default";


	STARTUPINFO			sInfo = { 0 };
	PROCESS_INFORMATION piProcInfo = { 0 };

	sInfo.cb = sizeof(STARTUPINFO);
	sInfo.lpDesktop = "winsta0\\default";



	if (::CreateProcess(NULL, (char *)pApplication->mBinary.c_str(),		
		NULL,
		NULL,
		TRUE,
		NORMAL_PRIORITY_CLASS | CREATE_NEW_CONSOLE,
		NULL,
		NULL,
		&sInfo,
		&piProcInfo))
	{

		char messageToClient[MAX_MSG_LEN + 1];
		memset(messageToClient, 0, sizeof(messageToClient));
		strcpy(messageToClient, "Blender Launched and Render will be started");
		pApplication->pclientConnection->sendMessage(string(messageToClient));



		WaitForSingleObject(piProcInfo.hProcess, pApplication->mWait * MINUTES);
		::CloseHandle(piProcInfo.hThread);
		::CloseHandle(piProcInfo.hProcess);

		strcpy(messageToClient, "Rendering completed");
		pApplication->pclientConnection->sendMessage(string(messageToClient));


	}
	else
	{
		char messageToClient[MAX_MSG_LEN + 1];
		memset(messageToClient, 0, sizeof(messageToClient));
		sprintf(messageToClient, "Blender failed to start. Error Code %0x", GetLastError());
		pApplication->pclientConnection->sendMessage(string(messageToClient));

	}




	//// this structure will contain all the data this callback will work on
	//myThreadArgument* clientArgument = (myThreadArgument*)threadInfo;

	//// the semamphore to protect the access to the std output
	//mySemaphore* coutSemaphore = clientArgument->getCoutSemaphore();

	//// get the client connection: receiving messages from client and
	//// sending messages to the client will all be done by using
	//// this client connection
	//myTcpSocket* clientConnection = clientArgument->getClientConnect();
	//string clientName = clientArgument->getHostName();

	//// the server is communicating with this client here
	//while (1)
	//{


	//	// write to the console and the log file, so lock the semaphore
	//	coutSemaphore->lock();

	//	cout << "[RECV fr " << clientName << "]: " << messageFromClient << endl;
	//	winLog << "[RECV fr " << clientName << "]: " << messageFromClient << endl;

	//	// if the client wants to discount
	//	if (messageFromClient.compare("quit") == 0 || messageFromClient.compare("Quit") == 0)
	//	{
	//		coutSemaphore->unlock();
	//		break;
	//	}
	//	else // send to the client
	//	{

	//		char messageToClient[MAX_MSG_LEN + 1];
	//		memset(messageToClient, 0, sizeof(messageToClient));
	//		cout << "[SEND to " << clientName << "]: ";
	//		cin.getline(messageToClient, MAX_MSG_LEN);
	//		winLog << "[SEND to " << clientName << "]: " << messageToClient << endl;
	//		clientConnection->sendMessage(string(messageToClient));
	//		coutSemaphore->unlock();
	//	}
	//}

	//// if we reach here, this session with the client is done,
	//// so we set the event on this thread to inform the main
	//// control that this session is finished
	//clientArgument->getExitEvent()->setEvent();
	return 1;
}

CApplication::CApplication(string binary, myTcpSocket* clientConnection, LPTHREAD_START_ROUTINE pThreadFunc,
	LPVOID pThreadFuncParameter, DWORD exeFlags, DWORD sSize, BOOL inheritable, long Wait) : myThread(pThreadFunc,
	 this,  exeFlags,  sSize,  inheritable)

{
	mWait = Wait;
	mBinary = binary;
	pclientConnection = clientConnection; 



}


CApplication::~CApplication()
{

}

void CApplication::execute()
{


	myThread::execute();


}
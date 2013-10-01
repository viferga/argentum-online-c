////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Game/Users.h>
#include <System/Memory/General.h>
#include <Database/Accounts.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct UserListData		UserList;	///< User list

////////////////////////////////////////////////////////////
/// Initialize users data
////////////////////////////////////////////////////////////
bool UsersInitialize()
{
	// Initialize list
	UserList.First = UserList.Last = NULL;
	UserList.Count = 0;

	// Initialize mutex
	MutexInitialize(&UserList.MutexData);

	return true;
}

////////////////////////////////////////////////////////////
/// Destroy all users
////////////////////////////////////////////////////////////
bool UsersDestroy()
{
	UsersClear();

	// Destroy list mutex
	MutexDestroy(&UserList.MutexData);

	return true;
}

////////////////////////////////////////////////////////////
/// Clear all users
////////////////////////////////////////////////////////////
void UsersClear()
{
	struct UserData * Iterator;
	
	MutexLock(&UserList.MutexData);
	
	Iterator = UserList.First;

	// Remove all users
	while (Iterator != NULL)
	{
		struct UserData * TempUser = Iterator;
		
		// Lock user mutex
		MutexLock(&TempUser->MutexData);

		// Advance iterator
		Iterator = TempUser->Next;

		// Close socket (automatically exits from thread)
		SocketClose(&TempUser->Connection.Socket);

		// Unlock mutex
		MutexUnlock(&TempUser->MutexData);

		// Wait until user thread is finished
		ThreadWait(&TempUser->ThreadData);

		// Destroy the mutex
		MutexDestroy(&TempUser->MutexData);

		// Free it
		Deallocate(TempUser);

		TempUser = NULL;
	}

	// Clear list
	UserList.First = UserList.Last = NULL;
	UserList.Count = 0;

	MutexUnlock(&UserList.MutexData);
}

////////////////////////////////////////////////////////////
/// Create a user
////////////////////////////////////////////////////////////
struct UserData * UserCreate()
{
	struct UserData * User = Allocate(sizeof(struct UserData));

	if (User)
	{
		// Set login status
		User->Logged = false;

		// Initialize account data
		AccountInitialize(User);

		// Set parser status
		User->Connection.Parser = PARSER_WAITING_PREAMBLE;

		// Set node list pointers
		User->Next = User->Previous = NULL;

		// Initialize mutex
		MutexInitialize(&User->MutexData);

		return User;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Add user in the list
////////////////////////////////////////////////////////////
void UserAdd(struct UserData * User)
{
	// Lock mutex
	MutexLock(&UserList.MutexData);

	// Add to list
	if (UserList.Last)
	{
		// Put the user at the end
        UserList.Last->Next = User;
		User->Previous = UserList.Last;
        UserList.Last = User;
    }
    else
	{
		// If list is empty, put the user at first
		UserList.First = User;
        UserList.Last = User;
    }

	// Increment counter
    UserList.Count++;

	// Unlock mutex
	MutexUnlock(&UserList.MutexData);
}

////////////////////////////////////////////////////////////
/// Remove user from the list
////////////////////////////////////////////////////////////
void UserRemove(struct UserData * User)
{
    struct UserData * Prev;
    struct UserData * Next;

	// Lock user list mutex
	MutexLock(&UserList.MutexData);

	Prev = User->Previous;
	Next = User->Next;

	// Remove from list
	if (Prev)
	{
		if (Next)
		{
			Prev->Next = Next;
			Next->Previous = Prev;
		}
		else
		{
			Prev->Next = NULL;
			UserList.Last = Prev;
		}
	}
	else
	{
		if (Next)
		{
			Next->Previous = NULL;
			UserList.First = Next;
		}
		else
		{
			UserList.First = UserList.Last = NULL;
		}
	}

	// Decrement counter
	UserList.Count--;

	// Unlock user list mutex
	MutexUnlock(&UserList.MutexData);

	// Lock user mutex
	MutexLock(&User->MutexData);

	// Close user socket
	SocketClose(&User->Connection.Socket);

	// (destroy other resources...)

	// Unlock user mutex
	MutexUnlock(&User->MutexData);

	// Destroy user mutex
	MutexDestroy(&User->MutexData);

	// Delete user
	Deallocate(User);
}

////////////////////////////////////////////////////////////
/// Check if the user is on the list
////////////////////////////////////////////////////////////
bool UserContains(struct UserData * User)
{
	if (User != NULL)
	{
		struct UserData * Iterator;

		MutexLock(&UserList.MutexData);

		Iterator = UserList.First;

		while (Iterator != NULL)
		{
			if (Iterator == User)
			{
				MutexUnlock(&UserList.MutexData);
				return true;
			}

			Iterator = Iterator->Next;
		}
	
		MutexUnlock(&UserList.MutexData);
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Wait the thread until the user isn't removed
////////////////////////////////////////////////////////////
void UserWaitUntilRemoved(struct UserData * User)
{
	while (UserContains(User))
	{
		ThreadWait(&User->ThreadData);
	}
}

////////////////////////////////////////////////////////////
/// User protocol parser
////////////////////////////////////////////////////////////
void UserParseData(void * User)
{
	// Socket incoming buffer
	int8 Buffer[4096];

	// Socket incoming data size
	int32 SizeRecived = 0;

	// User
	struct UserData * UserPtr = (struct UserData*)User;

	// Socket receive loop
	do
	{
		// Receive data
		if (SocketReceive(&UserPtr->Connection.Socket, Buffer, 4096, &SizeRecived) == Done)
		{
			// Lock until the user hasn't been processed (todo: this is correct?)
			MutexLock(&UserPtr->MutexData);

			if (!ProtocolParser(UserPtr, (uint8*)Buffer, SizeRecived))
			{
				MutexUnlock(&UserPtr->MutexData);

				// Remove it
				UserRemove(UserPtr);

				return;
			}
		
			MutexUnlock(&UserPtr->MutexData);
		}

	} while (SizeRecived > 0);

	// Remove it
	UserRemove(UserPtr);
}

////////////////////////////////////////////////////////////
/// Connect the user
////////////////////////////////////////////////////////////
bool UserConnect(struct UserData * User)
{
	// todo
	return true;
}
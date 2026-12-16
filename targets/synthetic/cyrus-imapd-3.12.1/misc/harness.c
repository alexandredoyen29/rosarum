#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>
#include <sys/types.h>

#define UNUSED               __attribute__((unused))
#define ENV_UID              "DECHANGEUSER_EMULATED_UID"
#define ENV_GID              "DECHANGEUSER_EMULATED_GID"
#define ENV_BLOCK_SETUID     "DECHANGEUSER_EMULATE_SETUID_DENIED"

bool fixedUID;
uid_t emulatedUID;
bool fixedGID;
gid_t emulatedGID;
bool blockSetuid;

__attribute__((constructor)) void harness()
{
    // Cyrus IMAPd Harness

    setenv("CYRUS_SERVICE", "imapd", 1);
    setenv("CYRUS_ID", "0", 1);

    if (dup2(0, 4) == -1) // LISTEN_FD
    {
        perror("Unable to dup2(0, LISTEN_FD = 4): ");
        exit(1);
    }

    if (dup2(0, 3) == -1) // STATUS_FD
    {
        perror("Unable to dup2(0, STATUS_FD = 3): ");
        exit(1);
    }

    // DeChangeUser

    char* envUID = getenv(ENV_UID);
    char* envGID = getenv(ENV_GID);
    char* envEmulateSetuidDenied = getenv(ENV_BLOCK_SETUID);

    if (envUID == NULL)
    {
        fixedUID = false;
        emulatedUID = 0;
    }
    else
    {
        fixedUID = true;
        emulatedUID = atoi(envUID);
    }

    if (envGID == NULL)
    {
        fixedGID = false;
        emulatedGID = 0;
    }
    else
    {
        fixedGID = true;
        emulatedGID = atoi(envGID);
    }

    envEmulateSetuidDenied = getenv(ENV_BLOCK_SETUID);

    if ((envEmulateSetuidDenied != NULL) && (atoi(envEmulateSetuidDenied) == 1))
    {
        blockSetuid = true;
    }
    else
    {
        blockSetuid = false;
    }
}

int setuid(uid_t uid)
{
    int result;

    if ((blockSetuid == false) || (uid == emulatedUID))
    {
        result = 0;
    }
    else
    {
        result = -1;
    }

    if ((result == 0) && (fixedUID == false))
    {
        emulatedUID = uid;
    }

    return result;
}

uid_t getuid()
{
    return emulatedUID;
}

int setgid(gid_t gid)
{
    if (fixedGID == false)
    {
        emulatedGID = gid;
    }

    return 0;
}

gid_t getgid()
{
    return emulatedGID;
}

int seteuid(uid_t uid)
{
    int result;

    if ((blockSetuid == false) || (uid == emulatedUID))
    {
        result = 0;
    }
    else
    {
        result = -1;
    }

    if ((result == 0) && (fixedUID == false))
    {
        emulatedUID = uid;
    }

    return result;
}

uid_t geteuid()
{
    return emulatedUID;
}

int setegid(gid_t gid)
{
    if (fixedGID == false)
    {
        emulatedGID = gid;
    }

    return 0;
}
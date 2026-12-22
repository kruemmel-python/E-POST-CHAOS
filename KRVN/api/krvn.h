#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
enum krvn_op { KRVN_NEW=1,KRVN_FREE,KRVN_CREATE,KRVN_JOIN,KRVN_PARSE,KRVN_INVITE,KRVN_POLL,KRVN_STATS,KRVN_ACCEPT,KRVN_DISCONNECT,KRVN_READ,KRVN_WRITE,KRVN_SEND,KRVN_RECEIVE,KRVN_STOP,KRVN_OPEN,KRVN_CLOSE,KRVN_LEAVE,KRVN_META,KRVN_BROWSE,KRVN_ROOM,KRVN_SHORT,KRVN_SUCCESSOR,KRVN_RECLAIM,KRVN_UPDATE };
enum krvn_result { KRVN_AGAIN=0,KRVN_EOF=-1,KRVN_INVALID=-2,KRVN_LIMIT=-3,KRVN_STATE=-4,KRVN_UNSUPPORTED=-5 };
typedef struct krvn_request {
 uint64_t handle;
 uint32_t op,peer,length,capacity;
 void *buffer;
} krvn_request;
int32_t krvn_v1(krvn_request*);
#ifdef __cplusplus
}
#endif

#ifndef __AIOCAPI_H__
#define __AIOCAPI_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <Python.h>

#define AioCAPI_MODULE_NAME "aiocapi._aiocapi"
#define AioCAPI_CAPI_NAME "CAPI"
#define AioCAPI_CAPSULE_NAME AioCAPI_MODULE_NAME "." AioCAPI_CAPI_NAME

/* increment when the capsule adds something new */
#define AioCAPI_VERSION 1


typedef enum {
    /* Error is an addtional feature to help programmers error check. */
    FUT_ERROR = -1,
    FUT_PENDING = 0,
    FUT_CANCELLED = 1,
    FUT_FINISHED = 2
} FutureState;

typedef struct _aio_capi AioCAPI;

/* Setup is based off Multidict's Newer C-API */

struct _aio_capi {

    /* Module state */
    void* state;

    /* C-API Version */
    int version;

    /* Types */
    PyTypeObject* Future_Type;
    PyTypeObject* Task_Type;

    /* Exceptions */
    PyObject* Exc_CancelledError;
    PyObject* Exc_InvalidStateError;


    /* Future API */
    PyObject* (*Future_New)(void* state, PyObject* loop);

    /* Future functions, 0: success  -1: failure */
    int (*Future_SetResult)(void* state, PyObject* self, PyObject* result);
    int (*Future_SetException)(void* state, PyObject* self, PyObject* exc);
    int (*Future_Cancel)(void* state, PyObject* self, PyObject* msg);
    int (*Future_Done)(void* state, PyObject* self);
    int (*Future_Cancelled)(void* state, PyObject* self);
    int (*Future_AddDoneCallback)(void* state, PyObject* self, PyObject* fn, PyObject* context);
    Py_ssize_t (*Future_RemoveDoneCallback)(void* state, PyObject* self, PyObject* fn);

    /* Future Getters */
    int (*Future_GetState)(void* state, PyObject* self);
    PyObject* (*Future_GetLoop)(void* state, PyObject* self);
    PyObject* (*Future_GetCallbacks)(void* state, PyObject* self);


    /* Future object Outcomes vary so this should 
     * utilize the integer approch. */

    /* 0: success -1: exception raised. */
    int (*Future_GetResult)(void* state, PyObject* self, PyObject** result);

    /* 0: success 1: have exception -1: raised exception.*/
    int (*Future_GetException)(void* state, PyObject* self, PyObject** exception);
    

    /* Task API */
    
    /* parameters of Task_New can be simply left blank if a 
     * python version doesn't support it. */
    PyObject* (*Task_New)(void* state, 
        PyObject* coro, 
        PyObject* loop, 
        PyObject* name, 
        PyObject* context,
        int eager_start
    );
    
    /* Task Getters */
    PyObject* (*Task_GetCoro)(void* state, PyObject* self);
    PyObject* (*Task_GetName)(void* state, PyObject* self);
    PyObject* (*Task_GetConext)(void* state, PyObject* self);

    /* Task Setters */
    int (*Task_SetName)(void* state, PyObject* self, PyObject* name);

    int (*Task_Cancel)(void* state, PyObject* self, PyObject* msg);

    /* 3.11+ */
    int (*Task_Cancelling)(void* state, PyObject* self);
    int (*Task_Uncancel)(void* state, PyObject* self);

    /* Other useful tooling, these detect both pure and C Python types. */
    int (*Asyncio_IsFuture)(void* state, PyObject* obj);
    int (*Asyncio_IsCoroutine)(void* state, PyObject* obj);
};


static inline int 
_AioCAPI_CheckAPIVersion(AioCAPI* capi)
{
    if (capi->version < AioCAPI_VERSION) {
        PyErr_Format(
            PyExc_RuntimeError,
            "AioCAPI version mismatch: this code was built "
            "against aiocapi.h version %d, but the "
            "installed aiocapi only provides version %d; "
            "upgrade aiocapi",
            AioCAPI_VERSION,
            capi->version
        );
        return -1;
    }
    return 0;
}

static inline AioCAPI*
Aio_GetCAPI(void)
{
    AioCAPI* capi =
        (AioCAPI*)PyCapsule_Import(AioCAPI_CAPSULE_NAME, 0);
    if (capi == NULL) {
        return NULL;
    }
    if (_AioCAPI_CheckAPIVersion(capi) < 0) {
        return NULL;
    }
    return capi;
}

#ifndef AIOCAPI_OMIT_API

static PyObject* 
Aio_Future_New(AioCAPI* capi, PyObject* loop){
    return capi->Future_New(capi->state, loop);
}

static int 
Aio_Future_SetResult(AioCAPI* capi, PyObject* self, PyObject* result){
    return capi->Future_SetResult(capi->state, self, result);
}

static int 
Aio_Future_SetException(AioCAPI* capi, PyObject* self, PyObject* exc){
    return capi->Future_SetException(capi->state, self, exc);
}

static int 
Aio_Future_Cancel(AioCAPI* capi, PyObject* self, PyObject* msg){
    return capi->Future_Cancel(capi->state, self, msg);
}

/* Omits the message parameter (Can be faster than Aio_Future_Cancel) */
static int 
Aio_Future_CancelNoMessage(AioCAPI* capi, PyObject* self){
    return capi->Future_Cancel(capi->state, self, NULL);
}

static int 
Aio_Future_Done(AioCAPI* capi, PyObject* self){
    return capi->Future_Done(capi->state, self);
}

static int 
Aio_Future_Cancelled(AioCAPI* capi, PyObject* self){
    return capi->Future_Cancelled(capi->state, self);
}

static int 
Aio_Future_AddDoneCallback(AioCAPI* capi, PyObject* self, PyObject* fn, PyObject* context){
    return capi->Future_AddDoneCallback(capi->state, self, fn, context);
}

static int 
Aio_Future_AddDoneCallbackNoContext(AioCAPI* capi, PyObject* self, PyObject* fn){
    return capi->Future_AddDoneCallback(capi->state, self, fn, NULL);
}

static Py_ssize_t 
Aio_Future_RemoveDoneCallback(AioCAPI* capi, PyObject* self, PyObject* fn){
    return capi->Future_RemoveDoneCallback(capi->state, self, fn);
}

static FutureState 
Aio_Future_GetState(AioCAPI* capi, PyObject* self){
    return capi->Future_GetState(capi->state, self);
}

static PyObject* 
Aio_Future_GetLoop(AioCAPI* capi, PyObject* self){
    return capi->Future_GetLoop(capi->state, self);
}

static PyObject* 
Aio_Future_GetCallbacks(AioCAPI* capi, PyObject* self){
    return capi->Future_GetCallbacks(capi->state, self);
}

static int 
Aio_Future_GetResult(AioCAPI* capi, PyObject* self, PyObject** result){
    return capi->Future_GetResult(capi->state, self, result);
}


static int 
Aio_Future_GetException(AioCAPI* capi, PyObject* self, PyObject** exception){
    return capi->Future_GetException(capi->state, self, exception);
}

static PyObject* 
Aio_Task_New(
    AioCAPI* capi, 
    PyObject* coro, 
    PyObject* loop, 
    PyObject* name, 
    PyObject* context,
    int eager_start
){
    return capi->Task_New(
        capi->state, coro, loop, name, context, eager_start
    );
}

static PyObject* 
Aio_Task_GetCoro(AioCAPI* capi, PyObject* self){
    return capi->Task_GetCoro(capi->state, self);
}
static PyObject* 
Aio_Task_GetName(AioCAPI* capi, PyObject* self){
    return capi->Task_GetName(capi->state, self);
}
static PyObject* 
Aio_Task_GetContext(AioCAPI* capi, PyObject* self){
    return capi->Task_GetConext(capi->state, self);
}

static int 
Aio_Task_SetName(AioCAPI* capi, PyObject* self, PyObject* name){
    return capi->Task_SetName(capi->state, self, name);
}
static int 
Aio_Task_Cancel(AioCAPI* capi, PyObject* self, PyObject* msg){
    return capi->Task_Cancel(capi->state, self, msg);
}
static int 
Aio_Task_Cancelling(AioCAPI* capi, PyObject* self){
    return capi->Task_Cancelling(capi->state, self);
}
static int 
Aio_Task_Uncancel(AioCAPI* capi, PyObject* self){
    return capi->Task_Uncancel(capi->state, self);
}

static int 
Aio_IsFuture(AioCAPI* capi, PyObject* obj){
    return capi->Asyncio_IsFuture(capi->state, obj);
}

static int 
Aio_IsCoroutine(AioCAPI* capi, PyObject* obj){
    return capi->Asyncio_IsCoroutine(capi->state, obj);
}

static int 
Aio_Future_Check(AioCAPI* capi, PyObject* obj){
    return Py_IS_TYPE(obj, capi->Future_Type);
}

static int 
Aio_Future_CheckExact(AioCAPI* capi, PyObject* obj){
    return (Py_IS_TYPE(obj, capi->Future_Type) || PyObject_TypeCheck(obj, capi->Future_Type));
}

static int 
Aio_Task_Check(AioCAPI* capi, PyObject* obj){
    return Py_IS_TYPE(obj, capi->Task_Type);
}

static int 
Aio_Task_CheckExact(AioCAPI* capi, PyObject* obj){
    return (Py_IS_TYPE(obj, capi->Task_Type) || PyObject_TypeCheck(obj, capi->Task_Type));
}

/* for 3.9 backwards compatibility use Py_INCREF */
static PyObject*
Aio_CancelledError(AioCAPI* capi){
    Py_INCREF(capi->Exc_CancelledError);
    return capi->Exc_CancelledError;
}

static PyObject*
Aio_InvalidStateError(AioCAPI* capi){
    Py_INCREF(capi->Exc_InvalidStateError);
    return capi->Exc_InvalidStateError;
}

#endif /* AIOCAPI_OMIT_API */


#ifdef __cplusplus
}
#endif
#endif // __AIOCAPI_H__

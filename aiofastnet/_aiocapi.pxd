# cython: freethreading_compatible = True

cdef extern from "aiocapi.h":
    """
static AioCAPI* Pyx_AioAPI = NULL;

static int Pyx___import_aiocapi(){
    Pyx_AioAPI = Aio_GetCAPI();
    if (Pyx_AioAPI == NULL){
        return -1;
    }
    return 0;
}
    """
    # global capsule simillar to PyDateTimeAPI 
    # naming as Pyx_AioAPI because it's Cython
    # an advantage is that it doesn't underscore
    # the naming so that Cython doesn't break during
    # compilation. 
    AioCAPI* AioAPI "Pyx_AioAPI"
    AioCAPI* Aio_GetCAPI() except NULL
    int import_aiocapi "Pyx___import_aiocapi" () except -1



cdef extern from "aiocapi.h":
    """

static PyObject* 
Pyx__Aio_Future_GetResult(AioCAPI* capi, PyObject* self){
    PyObject* result = NULL;
    if (Aio_Future_GetResult(Pyx_AioAPI, self, &result) < 0){
        return NULL;
    }
    return result;
}

static PyObject* 
Pyx__Aio_Future_GetException(AioCAPI* capi, PyObject* self){
    PyObject* exc = NULL;
    int result = Aio_Future_GetException(Pyx_AioAPI, self, &exc);
    if (result == -1){
        return NULL;
    }
    if (result == 0){
        Py_RETURN_NONE;
    }
    return exc;
}
    """
    ctypedef enum FutureState:
        FUT_ERROR = -1
        FUT_PENDING = 0
        FUT_CANCELLED = 1
        FUT_FINISHED = 2
    

    ctypedef struct AioCAPI:
        pass

    object Aio_Future_New(AioCAPI* capi, object loop)
    int Aio_Future_SetResult(AioCAPI* capi, object self, object result) except -1
    int Aio_Future_SetException(AioCAPI* capi, object self, object exc) except -1
    int Aio_Future_Cancel(AioCAPI* capi, object self, object msg) except -1
    int Aio_Future_CancelNoMessage(AioCAPI* capi, object self) except -1
    int Aio_Future_Done(AioCAPI* capi, object self) except -1
    int Aio_Future_Cancelled(AioCAPI* capi, object self) except -1
    int Aio_Future_AddDoneCallback(AioCAPI* capi, object self, object fn, object context) except -1
    int Aio_Future_AddDoneCallbackNoContext(AioCAPI* capi, object self, object fn) except -1
    Py_ssize_t Aio_Future_RemoveDoneCallback(AioCAPI* capi, object self, object fn) except -1
    FutureState Aio_Future_GetState(AioCAPI* capi, object self) except FUT_ERROR
    object Aio_Future_GetLoop(AioCAPI* capi, object self)

    
    list Aio_Future_GetCallbacks(AioCAPI* capi, object self)
    
    # Modified getters
    object Pyx__Aio_Future_GetResult(AioCAPI* capi, object self)
    object Pyx__Aio_Future_GetException(AioCAPI* capi, object self)
    object Aio_Task_New(
        AioCAPI* capi, 
        object coro, 
        object loop, 
        object name, 
        object context,
        int eager_start
    )
    object Aio_Task_GetName(AioCAPI* capi, object self)
    object Aio_Task_GetCoro(AioCAPI* capi, object self)
    object Aio_Task_GetContext(AioCAPI* capi, object self)
    int Aio_Task_SetName(AioCAPI* capi, object self, object name) except -1
    int Aio_Task_Cancel(AioCAPI* capi, object self, object msg) except -1
    int Aio_Task_Cancelling(AioCAPI* capi, object self) except -1
    int Aio_Task_Uncancel(AioCAPI* capi, object self) except -1

    bint Aio_IsFuture(AioCAPI* capi, object obj) except -1
    bint Aio_IsCoroutine(AioCAPI* capi, object obj) except -1
    bint Aio_Future_Check(AioCAPI* capi, object obj) except -1
    bint Aio_Future_CheckExact(AioCAPI* capi, object obj) except -1
    bint Aio_Task_Check(AioCAPI* capi, object obj) except -1
    bint Aio_Task_CheckExact(AioCAPI* capi, object obj) except -1
    object Aio_CancelledError(AioCAPI* capi)
    object Aio_InvalidStateError(AioCAPI* capi)



cdef inline object Future_New(object loop):
    return Aio_Future_New(AioAPI, loop)

cdef inline int Future_SetResult(object self, object result) except -1:
    return Aio_Future_SetResult(AioAPI, self, result)

cdef inline int Future_SetException(object self, object exc) except -1:
    return Aio_Future_SetException(AioAPI, self, exc)

cdef inline int Future_Cancel(object self, object msg) except -1:
    return Aio_Future_Cancel(AioAPI, self, msg)


# Omits the message parameter (Can be faster than Aio_Future_Cancel)
cdef inline int Future_CancelNoMessage(object self) except -1:
    return Aio_Future_CancelNoMessage(AioAPI, self)

cdef inline int Future_Done(object self):
    return Aio_Future_Done(AioAPI, self)

cdef inline int Future_Cancelled(object self):
    return Aio_Future_Cancelled(AioAPI, self)

cdef inline int Future_AddDoneCallback(object self, object fn, object context):
    return Aio_Future_AddDoneCallback(AioAPI, self, fn, context)


cdef inline int Future_AddDoneCallbackNoContext(object self, object fn):
    return Aio_Future_AddDoneCallback(AioAPI, self, fn, None)


cdef inline Py_ssize_t Future_RemoveDoneCallback(object self, object fn):
    return Aio_Future_RemoveDoneCallback(AioAPI, self, fn)


cdef inline FutureState Future_GetState(object self) except FUT_ERROR:
    return Aio_Future_GetState(AioAPI, self)


cdef inline object Future_GetLoop(object self):
    return Aio_Future_GetLoop(AioAPI, self)


cdef inline object Future_GetCallbacks(object self):
    return Aio_Future_GetCallbacks(AioAPI, self)

cdef inline object Future_GetResult(object self):
    return Pyx__Aio_Future_GetResult(AioAPI, self)

cdef inline object Future_GetException(object self):
    return Pyx__Aio_Future_GetException(AioAPI, self)


cdef inline object Task_New(
    object coro, 
    object loop, 
    object name, 
    object context,
    int eager_start
):
    return Aio_Task_New(
        AioAPI, coro, loop, name, context, eager_start
    )


cdef inline object Task_GetCoro(object self):
    return Aio_Task_GetCoro(AioAPI, self)

cdef inline object Task_GetName(object self):
    return Aio_Task_GetName(AioAPI, self)

cdef inline object Task_GetContext(object self):
    return Aio_Task_GetContext(AioAPI, self)

cdef inline int Task_SetName(object self, object name) except -1: 
    return Aio_Task_SetName(AioAPI, self, name)

cdef inline int Task_Cancel(object self, object msg) except -1:
    return Aio_Task_Cancel(AioAPI, self, msg)


cdef inline int Task_Cancelling(object self) except -1:
    return Aio_Task_Cancelling(AioAPI, self)

cdef inline int Task_Uncancel(object self) except -1:
    return Aio_Task_Uncancel(AioAPI, self)

cdef inline int IsFuture(object obj) except -1:
    return Aio_IsFuture(AioAPI, obj)

cdef inline int IsCoroutine(object obj) except -1:
    return Aio_IsCoroutine(AioAPI, obj)

cdef inline int Future_Check(object obj) except -1:
    return Aio_Future_Check(AioAPI, obj)

cdef inline int Future_CheckExact(object obj) except -1:
    return Aio_Future_CheckExact(AioAPI, obj)

cdef inline int Task_Check(object obj) except -1:
    return Aio_Task_Check(AioAPI, obj)

cdef inline int Task_CheckExact(object obj) except -1:
    return Aio_Task_CheckExact(AioAPI, obj)

# imports asyncio.CancelledError
cdef inline object Get_CancelledError():
    return Aio_CancelledError(AioAPI)

# imports asyncio.InvalidStateError
cdef inline object Get_InvalidStateError():
    return Aio_InvalidStateError(AioAPI)



# enable cdef subclassing of asyncio types as an additional speedboost.
cdef extern from "aiocapi_types.h":
    ctypedef struct PyFutureObject:
        pass

    ctypedef struct PyTaskObject:
        pass

    ctypedef extern class _asyncio.Future [object PyFutureObject]: # type: ignore
        pass # type: ignore

    ctypedef extern class _asyncio.Task [object PyTaskObject]: # type: ignore 
        pass  # type: ignore

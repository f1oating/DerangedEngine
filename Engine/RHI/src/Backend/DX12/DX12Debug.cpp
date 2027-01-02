//
// Created by alan on 30/12/2026.
//

#include "Backend/DX12/DX12Debug.h"

namespace dx {

void DX12Debug::LogHRESULT(HRESULT hr) {
    switch (hr) {
        case S_OK: LogInfo("No error occured (S_OK)"); break;
        case S_FALSE: LogInfo("Successful but nonstandard completion (S_FALSE)"); break;

        case E_FAIL: LogError("Unspecified failure (E_FAIL)"); break;
        case E_INVALIDARG: LogError("One or more arguments are not valid (E_INVALIDARG)"); break;
        case E_OUTOFMEMORY: LogError("Failed to allocate necessary memory (E_OUTOFMEMORY)"); break;
        case E_NOTIMPL: LogError("Not implemented (E_NOTIMPL)"); break;

        case DXGI_ERROR_ACCESS_DENIED: LogError(
            "You tried to use a resource to which you did not have the required access privileges. \
            This error is most typically caused when you write to a shared resource with read-only access \
            (DXGI_ERROR_ACCESS_DENIED)"); break;
        case DXGI_ERROR_ACCESS_LOST: LogError(
            "The desktop duplication interface is invalid. The desktop duplication interface typically becomes invalid \
            when a different type of image is displayed on the desktop (DXGI_ERROR_ACCESS_LOST)"); break;
        case DXGI_ERROR_ALREADY_EXISTS: LogError(
            "The desired element already exists. This is returned by DXGIDeclareAdapterRemovalSupport if it is not \
            the first time that the function is called (DXGI_ERROR_ALREADY_EXISTS)"); break;
        case DXGI_ERROR_CANNOT_PROTECT_CONTENT: LogError(
            "DXGI can't provide content protection on the swap chain. This error is typically caused by an older \
            driver, or when you use a swap chain that is incompatible with content protection \
            (DXGI_ERROR_CANNOT_PROTECT_CONTENT)"); break;
        case DXGI_ERROR_DEVICE_HUNG: LogError(
            "The application's device failed due to badly formed commands sent by the application. \
            This is a design-time issue that should be investigated and fixed (DXGI_ERROR_DEVICE_HUNG)"); break;
        case DXGI_ERROR_DEVICE_REMOVED: LogError(
            "The video card has been physically removed from the system, or a driver upgrade for the video card has \
            occurred. The application should destroy and recreate the device. For help debugging the problem, call \
            ID3D10Device::GetDeviceRemovedReason (DXGI_ERROR_DEVICE_REMOVED)"); break;
        case DXGI_ERROR_DEVICE_RESET: LogError(
            "The device failed due to a badly formed command. This is a run-time issue; \
            The application should destroy and recreate the device (DXGI_ERROR_DEVICE_RESET)"); break;
        case DXGI_ERROR_DRIVER_INTERNAL_ERROR: LogError(
            "The driver encountered a problem and was put into the device removed state \
            (DXGI_ERROR_DRIVER_INTERNAL_ERROR)"); break;
        case DXGI_ERROR_FRAME_STATISTICS_DISJOINT: LogError(
            "An event (for example, a power cycle) interrupted the gathering of presentation statistics \
            (DXGI_ERROR_FRAME_STATISTICS_DISJOINT)"); break;
        case DXGI_ERROR_GRAPHICS_VIDPN_SOURCE_IN_USE: LogError(
            "The application attempted to acquire exclusive ownership of an output, but failed because some other \
            application (or device within the application) already acquired ownership \
            (DXGI_ERROR_GRAPHICS_VIDPN_SOURCE_IN_USE)"); break;
        case DXGI_ERROR_INVALID_CALL: LogError(
            "The application provided invalid parameter data; \
            this must be debugged and fixed before the application is released (DXGI_ERROR_INVALID_CALL)"); break;
        case DXGI_ERROR_MORE_DATA: LogError(
            "The buffer supplied by the application is not big enough to hold the requested data \
            (DXGI_ERROR_MORE_DATA)"); break;
        case DXGI_ERROR_NAME_ALREADY_EXISTS: LogError(
            "The supplied name of a resource in a call to IDXGIResource1::CreateSharedHandle \
            is already associated with some other resource (DXGI_ERROR_NAME_ALREADY_EXISTS)"); break;
        case DXGI_ERROR_NONEXCLUSIVE: LogError(
            "A global counter resource is in use, and the Direct3D \
            device can't currently use the counter resource (DXGI_ERROR_NONEXCLUSIVE)"); break;
        case DXGI_ERROR_NOT_CURRENTLY_AVAILABLE: LogError(
            "The resource or request is not currently available, but it might become available later \
            (DXGI_ERROR_NOT_CURRENTLY_AVAILABLE)"); break;
        case DXGI_ERROR_NOT_FOUND: LogError(
            "When calling IDXGIObject::GetPrivateData, the GUID passed in is not recognized as one previously passed \
            to IDXGIObject::SetPrivateData or IDXGIObject::SetPrivateDataInterface. When calling \
            IDXGIFactory::EnumAdapters or IDXGIAdapter::EnumOutputs, the enumerated ordinal is out of range \
            (DXGI_ERROR_NOT_FOUND)"); break;
        case DXGI_ERROR_RESTRICT_TO_OUTPUT_STALE: LogError(
            "The DXGI output (monitor) to which the swap chain content was \
            restricted is now disconnected or changed (DXGI_ERROR_RESTRICT_TO_OUTPUT_STALE)"); break;
        case DXGI_ERROR_SDK_COMPONENT_MISSING: LogError(
            "The operation depends on an SDK component that is missing or mismatched \
            (DXGI_ERROR_SDK_COMPONENT_MISSING)"); break;
        case DXGI_ERROR_SESSION_DISCONNECTED: LogError(
            "The Remote Desktop Services session is currently disconnected (DXGI_ERROR_SESSION_DISCONNECTED)"); break;
        case DXGI_ERROR_UNSUPPORTED: LogError(
            "The requested functionality is not supported by the device or the driver (DXGI_ERROR_UNSUPPORTED)"); break;
        case DXGI_ERROR_WAIT_TIMEOUT: LogError(
            "The time-out interval elapsed before the next desktop frame was available \
            (DXGI_ERROR_WAIT_TIMEOUT)"); break;
        case DXGI_ERROR_WAS_STILL_DRAWING: LogError(
            "The GPU was busy at the moment when a call was made to perform an operation, \
            and did not execute or schedule the operation (DXGI_ERROR_WAS_STILL_DRAWING)"); break;
        default: LogError("Unrecognized error code"); break;
    }
}

bool DX12Debug::CheckHRESULT(HRESULT hr, std::source_location location) {
    bool success = SUCCEEDED(hr);
    if (!success) {
        LogLocation(location);
        LogHRESULT(hr);
    }
    return success;
}
} // dx
//
// Created by alan on 30/12/2026.
//

#ifndef DERANGEDENGINE_DX12DEBUG_H
#define DERANGEDENGINE_DX12DEBUG_H

#include "Debug.h"
#include <d3d12.h>

namespace dx {

class DX12Debug : public Debug {
public:
    static void LogHRESULT(HRESULT hr);

    static bool CheckHRESULT(HRESULT hr, std::source_location location = std::source_location::current());

};

} // dx

#endif //DERANGEDENGINE_DX12DEBUG_H

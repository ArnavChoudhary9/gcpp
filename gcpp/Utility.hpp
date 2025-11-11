#pragma once

#if defined(__GCPP_DEBUG__)
    #include <iostream>
    void* operator new(std::size_t size) {
        void* p = std::malloc(size);
        std::cout << "[GCPP] Allocated " << size << " bytes at " << p << std::endl;
        return p;
    }

    void operator delete(void* p) noexcept {
        std::cout << "[GCPP] Freed memory at " << p << std::endl;
        std::free(p);
    }
#endif

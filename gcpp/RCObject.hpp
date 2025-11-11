#pragma once

#include "Utility.hpp"

#include <atomic>
#include <iostream>

namespace gcpp {
    class RCObject {
        friend class RCRefBase;
        std::atomic<size_t> m_RefCount;
    
    protected:
        RCObject() : m_RefCount(0) {}
        virtual ~RCObject() {
            #ifdef __GCPP_DEBUG__
            std::cout << "[GCPP][RCObject] Destroyed RCObject at " << this << std::endl;
            #endif
        }

    public:
        void AddRef() {
            m_RefCount.fetch_add(1, std::memory_order_relaxed);
            #ifdef __GCPP_DEBUG__
            std::cout << "[GCPP][RCObject] AddRef called. New RefCount: " << m_RefCount.load() << " for object at " << this << std::endl;
            #endif
        }

        void Release() {
            size_t newCount = m_RefCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
            #ifdef __GCPP_DEBUG__
            std::cout << "[GCPP][RCObject] Release called. New RefCount: " << newCount << " for object at " << this << std::endl;
            #endif
            if (newCount == 0) {
                delete this;
            }
        }

        size_t GetRefCount() const {
            return m_RefCount.load(std::memory_order_relaxed);
        }
    };
}
#pragma once

#include "Utility.hpp"
#include "RCObject.hpp"

namespace gcpp {
    template<typename T>
    class RCRef {
    private:
        T* m_Ptr;

        void AddRef() {
            if (m_Ptr) m_Ptr->AddRef();
        }

        void Release() {
            if (m_Ptr) m_Ptr->Release();
        }
    
    public:
        RCRef() : m_Ptr(nullptr) {}

        RCRef(T* ptr) : m_Ptr(ptr) {
            AddRef();
        }

        RCRef(const RCRef& other) : m_Ptr(other.m_Ptr) {
            AddRef();
        }

        RCRef(RCRef&& other) noexcept : m_Ptr(other.m_Ptr) {
            other.m_Ptr = nullptr;
        }

        ~RCRef() {
            Release();
        }

        RCRef& operator=(const RCRef& other) {
            if (this != &other) {
                Release();
                m_Ptr = other.m_Ptr;
                AddRef();
            }
            return *this;
        }

        RCRef& operator=(RCRef&& other) noexcept {
            if (this != &other) {
                Release();
                m_Ptr = other.m_Ptr;
                other.m_Ptr = nullptr;
            }
            return *this;
        }

        T* Get() const {
            return m_Ptr;
        }

        T& operator*() const {
            return *m_Ptr;
        }

        T* operator->() const {
            return m_Ptr;
        }

        explicit operator bool() const {
            return m_Ptr != nullptr;
        }
    };
}

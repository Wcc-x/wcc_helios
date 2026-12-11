#pragma once
#include <cstdint>
namespace {
    template<bool rtos_switch,uint32_t heap_size,uint8_t config_clock_size,uint8_t task_number>
    struct KernelConfig{
        constexpr bool rtos_switch_=rtos_switch;
        constexpr uint32_t heap_size_=heap_size;
        constexpr uint8_t config_clock_size_=config_clock_size;
        constexpr uint8_t task_number_=task_number;
    };

    template<class kernel_config>
    class ResourceAllocator{
        public:
        
    };
}
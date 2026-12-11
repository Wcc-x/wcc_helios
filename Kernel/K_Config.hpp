#pragma once
#include <cstdint>
#include <functional>
namespace Kernel{
    // class KernelConfig{
    //     private:
    //     /**
    //      * @brief 内核任务的基本接口
    //      */
    //     volatile bool rtos_switch_=false;//决定整个内核是否会打开
    //     volatile uint32_t heap_size_=0;//决定总的任务栈大小
    //     volatile uint32_t config_clock_size_=0;
    //     volatile uint8_t task_number_=0;
        
    //     public:
    //     KernelConfig(bool rtos_switch,uint32_t heap_size,uint8_t config_clock_size,uint8_t task_number):
    //     rtos_switch_(rtos_switch),heap_size_(heap_size),config_clock_size_(config_clock_size),task_number_(task_number){}
    
    // };
    template<bool rtos_switch,uint32_t heap_size,uint8_t config_clock_size,uint8_t task_number>
    class KernelConfig{
        public:
            KernelConfig():rtos_switch_(rtos_switch),heap_size_(heap_size),config_clock_size_(config_clock_size),task_number_(task_number){
                rtos_switch_=rtos_switch;
                heap_size_=heap_size;
                config_clock_size_=config_clock_size;
                task_number_=task_number;
            }
        private:
             bool rtos_switch_=false;//决定整个内核是否会打开
             uint32_t heap_size_=0;//决定总的任务栈大小
             uint32_t config_clock_size_=0;
             uint8_t task_number_=0;
        };

    template<class KernelConfig>
    class ResourceAllocator{
        private:
        struct TaskStack{
            config_LIST_VOLATILE uint8_t*
        stack_ptr_;
            uint32_t stack_size_;
        };
        /**-------------------------------------------------------------
         * @brief 用模版调用的形式创建内核任务的基本接口
         * 同时进行静态检查
         */
        KernelConfig KernelConfig_;
        static inline uint32_t heap_size_=static_cast<uint32_t>(KernelConfig_.heap_size_);
        static inline uint32_t config_clock_size_=static_cast<uint32_t>(KernelConfig_.config_clock_size_);
        static inline uint8_t task_number_=static_cast<uint8_t>(KernelConfig_.task_number_);
        //---------------------------------------------------------------
        /**‘
         * @brief 堆内存分配器
         * @param size 分配的内存大小
         * @return 分配的内存指针
         */
        [[nodiscard]] auto HeapAllocator()->void{
            // Implementation for stack allocation
            size_t each_heap_stack_size = heap_size_ / task_number_;//指定每个任务栈的大小
            size_t heap_stack_size = each_heap_stack_size * task_number_;//指定总的任务栈大小
            static inline auto *heap_to_task_stack[task_number_] = new uint8_t[each_heap_stack_size];//指向任务栈的指针
            return heap_to_task_stack;//返回堆指针
        }

        auto StackAllocator(uint32_t size)->void{
            static TaskStack task_stack_[task_number_];
            for(uint8_t i=0;i<task_number_;i++){
                task_stack_[i].stack_ptr_ = new uint8_t[size];
                task_stack_[i].stack_size_ = size;
            }
        }
        
    };

    template<class KernelConfig>
    class TaskDetails{
        public:
            using TaskFunction = std::function<void()>;
            TaskDetails(){
                task_function_=TaskFunction;
                task_stack_size_=static_cast<uint32_t>(KernelConfig::heap_size_)/static_cast<uint8_t>(KernelConfig::task_number_);
            }
        private:
            std::function<void()> task_function_;
            uint32_t task_stack_size_;
    };

    
        

}

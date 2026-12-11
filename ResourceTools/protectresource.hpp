#pragma once
#include <cstdint>
namespace ResourceTools{
    class immmovable{
        /**
         * @brief 防止被拷贝或者复制
         */
        public:
        immmovable()=delete;
        immmovable& operator=(const immmovable)=delete;
        immmovable(immmovable&)=delete;
        immmovable&& operator=(const immmovable&)=delete;
    };
    class ProtectResource:public immmovable{
        public:
        static void lock(){
#if defined(ENABLE_ARM_CORTEX_M)
            const auto primask=__get_PRIMASK();
            __disable_irq();

            if(lock_count_++==0){
                saved_primask_=primask;
                __DMB();
            }
#endif
        }
        static void unlock(){
#if defined(ENABLE_ARM_CORTEX_M)
            assert(lock_count_>0);//必须上锁才能解锁
            if(--lock_count_==0){
                __DMB();
                 __set_PRIMASK(saved_primask_);
            }
#endif

#if defined(ENABLE_ARM_CORTEX_R)
            const auto primask=__get_PRIMASK();
            __disable_irq();

            if(lock_count_++==0){
                saved_primask_=primask;
                __DMB();
            }
#endif
#if defined(ENABLE_ARM_CORTEX_A)
            const auto primask=__get_PRIMASK();
            __disable_irq();

            if(lock_count_++==0){
                saved_primask_=primask;
                __DMB();
            }
#endif
        }
        
        private:
            static inline int8_t lock_count_;
            static inline int8_t saved_primask_;            
    };
}
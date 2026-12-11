#pragma once
#include <cstdint>
#include "type.hpp"
namespace DateStructure{
    // template<typename T>
    // struct LIST{
    //     bool is_empty_=true;//判断链表是否为空
    //     uint32_t  volatile list_item_value_=0;//链表项的值
    //     LIST<T>*  volatile next_=nullptr;//指向下一个节点
    //     LIST<T>* volatile prev_=nullptr;//指向上一个节点
    //     xList* volatile pxContainer_=nullptr;//指向拥有此链表项的链表
    //     void* volatile pvOwner_=nullptr;//// 类 似 侵 入 式 链 表， 指 向 包 含 该 链 表 项 的 对 象 的 地 址
    //     T* volatile pvContainer_=nullptr;//// 指 向 拥 有 此 链 表 项 的 链 表

    //     bool is_right=false;//判断链表是否完整
    // };
    // struct MiniList{
    //     bool is_empty_=true;
    //     uint32_t  volatile list_item_value_=0;//排序值
    //     MiniList*  pre_=nullptr;
    //     MiniList*  next_=nullptr;
    // };
    // struct xList{
    //     uint32_t  volatile uxNumberOfItems_=0;//链表项的数量
    //     MiniList* volatile pxIndex_=nullptr;//指向链表的索引
    //     MiniList xListEnd_;//链表的结尾
    // };
    using list_item_=list_item;
    enum class list_status:uint8_t{
        list_empty=0,
        list_not_empty=1,
        list_ok,
    };
    struct xList{
        list_item_ volatile pxIndex_;//哨兵节点避免越界检查
        uint32_t  volatile uxNumberOfItems_=0;//链表项的数量
    };

    
    struct list_item{
        list_item* volatile next_=nullptr;
        list_item* volatile prev_=nullptr;
        xList* volatile ownerptr=nullptr;//指向拥有此链表项的链表,哨兵节点类型的链表，用于判断链表所属
    };
/**
 * @brief 链表迭代器
 * 迭代器的实现是通过指针的方式进行迭代，
 */
    struct list_item_iterator{
        xList* xlist_ptr_=nullptr;//所属链表
        list_item_* current=nullptr; //当前链表的所属位置
    };

    class operatelist{
        public:
        /**
         * @brief 初始化链表
         * @param xlist_ 链表指针
         * 实现思路是先判断是的否是空链表然后再闭环指向自己进行初始化
         */
        static list_status init_xlist(xList* xlist_){
            if(xlist_=nullptr){
                return list_status::list_empty;
            }
            xlist_->uxNumberOfItems_=0;
            xlist_->pxIndex_.next_= &xlist_->pxIndex_;
            xlist_->pxIndex_.prev_= &xlist_->pxIndex_;
        }
/**
 * @brief 初始化指向自身，避免指针垂悬，环形手法也可以作为校验
 */
        static list_status init_list_item(list_item_ list_item_){
            if(list_item_->ownerptr!=nullptr){
                return list_status::list_not_empty;
            }
            list_item_->next_=list_item_;
            list_item_->prev_=list_item_;
            list_item_->ownerptr=nullptr;//负责指向哨兵节点，用于确定链表的拥有者
            return list_status::list_ok;
        }
        //实现一个简单的链表插入
        static list_status list_add(list_item_* item_, xList* xlist_){
            if(item_==nullptr||xlist_==nullptr){
                return list_status::list_empty;
            }
            list_item_* last=xlist_->pxIndex_.prev_;
            xlist_->pxIndex_.prev_=item_;
            item_->prev_=last;
            item_->next_=&xlist_->pxIndex_;
            last->next_=item_;
            item_->ownerptr=xlist_;
            xlist_->uxNumberOfItems_++;
            return list_status::list_ok;
        }

        static list_status list_rmove(list_item_* item_, xList* xlist_){
            if(item_==nullptr||xlist_==nullptr){
                return list_status::list_empty;
            }
            if(item_->prev_==nullptr||item_->next_==nullptr){
                return list_status::list_empty;
                //判断是否是链表内的节点
            }
            if(item_->ownerptr!=xlist_){
                return list_status::list_empty;
                //判断是否属于本链表
            }
            list_item_* last=item_->prev_;
            list_item_* next=item_->next_;
            item_->prev_->next_=next;
            item_->next_->prev_=last;
            xlist_->uxNumberOfItems_--;

            item_->next_=item_;
            item_->prev_=item_;
            item_->ownerptr=nullptr;
            item_->list_item_value_=0;
            return list_status::list_ok;
        }

        /**
         * @brief 迭代链链表，用于任务检索
         */
        static list_status Get_List_iterator(xList* list_,list_item_iterator* iter){
            if(list_==nullptr||iter==nullptr){
                return list_status::list_empty;
            }
            iter->xlist_ptr_=list_;
            iter->current=&list_->pxIndex_.next_;//从哨兵列表开始
            return list_status::list_ok;
        }
        static list_status list_iterator_has_next(list_item_iterator* iter){
            if(iter==NULL){
            return list_status::list_empty;
            }
            return iter->current!=&iter->xlist_ptr_->pxIndex_;
        }
        static list_status list_iterator_next(list_item_iterator* iter,list_item_** item){
            if(iter==NULL||item==NULL){
                return list_status::list_empty;
            }
            *item=iter->current;
            iter->current=iter->current->next_;
            return list_status::list_ok;
        }
    };

}
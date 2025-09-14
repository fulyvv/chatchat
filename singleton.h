#ifndef SINGLETON_H
#define SINGLETON_H

#include "global.h"
/******************************************************************************
 *
 * @file       singleton.h
 * @brief      XXXX Function
 *
 * @author     F.L.Y.
 * @date       2025/09/13
 * @history
 *****************************************************************************/

template <typename T>
class Singleton{
protected:
    //protected类型，子类能够调用构造
    Singleton() = default;
    //删除拷贝构造和拷贝赋值
    Singleton(const Singleton<T>&) = delete;
    Singleton& operator=(const Singleton<T>&) = delete;

    static std::shared_ptr<T> _instance;

public:
    static std::shared_ptr<T> GetInstace(){
        static std::once_flag s_flag;
        std::call_once(s_flag, [&](){
            //为什么不用make_shared
            _instance = std::shared_ptr<T>(new T);
        });

        return _instance;
    }

    void PrintAddress(){
        std::cout << _instance.get() << std::endl;
    }

    //析构
    ~Singleton(){
        std::cout << "this is singleton destruct" << std::endl;
    }
};

//类外初始化
template <typename T>
std::shared_ptr<T> Singleton<T>::_instance = nullptr;

#endif // SINGLETON_H

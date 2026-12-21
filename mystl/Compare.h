//
// 通用比较器：优先级队列等结构默认按 operator< 确定优先级。
//

#ifndef UNTITLED1_COMPARE_H
#define UNTITLED1_COMPARE_H

template <typename T>
inline bool lt ( T const& a, T const& b ) { return a < b; } //a是否严格小于b

#endif //UNTITLED1_COMPARE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef struct {
    void *buffer;
    uint32_t head;
    uint32_t tail;
    uint32_t capacity; // 容量 (最多能存多少个元素)
    uint32_t item_size; // 每个元素占用的字节数
} GenericRingBuffer_t;
int grb_is_empty(GenericRingBuffer_t *rb);
int grb_is_full(GenericRingBuffer_t *rb);
uint32_t available(GenericRingBuffer_t *rb);
void grb_free(GenericRingBuffer_t *rb);
// 初始化函数,动态分配内存
int grb_init(GenericRingBuffer_t *rb, uint32_t capacity, uint32_t item_size) {
    if (rb->buffer != NULL) {
        grb_free(rb); // 防止重复初始化导致的内存泄漏
    }
    // 分配capacity * item_size 字节的内存
    rb->buffer = malloc(capacity * item_size);
    if (rb->buffer == NULL) return -1; // 内存分配失败
    rb->head = 0;
    rb->tail = 0;
    rb->capacity = capacity;
    rb->item_size = item_size;
    return  0;
}
// 泛型写入函数
int grb_put(GenericRingBuffer_t *rb, const void *data) {
    uint32_t next_head = (rb->head + 1) % rb->capacity;
    // 检查环形缓冲区是否已满
    if (grb_is_full(rb)) return -1; // 缓冲区已满
    // 计算目标内存地址:起始地址 + (索引 * 单个元素大小)
    void *dest = (uint8_t *)rb->buffer + (rb->head * rb->item_size);
    // 将外部传入的数据,整块拷贝进缓冲区中
    memcpy(dest, data, rb->item_size);
    // 更新head索引
    rb->head = next_head;
    return 0;
}
// 泛型读取函数
int grb_get(GenericRingBuffer_t *rb, void *data) {
    // 检查环形缓冲区是否为空
    if (grb_is_empty(rb)) return -1; // 空
    // 计算内存地址
    void *src = (uint8_t *)rb->buffer + (rb->tail * rb->item_size);
    // 将缓冲区的数据,整块拷贝进外部传入的变量中
    memcpy(data, src, rb->item_size);
    // 更新tail索引
    rb->tail = (rb->tail + 1) % rb->capacity;
    return 0;
}
// 摧毁函数,释放动态内存
void grb_free(GenericRingBuffer_t *rb) {
    if (rb->buffer != NULL) {
        free(rb->buffer);
        rb->buffer = NULL;
    }
}
int grb_is_empty(GenericRingBuffer_t *rb) {
    return rb->head == rb->tail;
}
int grb_is_full(GenericRingBuffer_t *rb) {
    return ((rb->head + 1) % rb->capacity) == rb->tail;
}
uint32_t available(GenericRingBuffer_t *rb) {
    return (rb->head + rb->capacity - rb->tail) % rb->capacity;
}
int main() {
    GenericRingBuffer_t rb = {0};
    // 场景1:存储整数
    grb_init(&rb, 10, sizeof(int));
    for (int i = 0; i < 10; i++) {
        int data = 100 + i;
        int ret = grb_put(&rb, &data);
        if (ret == 0) {
            printf("写入成功:%d (head=%d, tail=%d)\n", data, rb.head, rb.tail);
        } else {
            printf("写入失败,缓冲区已满(尝试写入%d)\n", data);
            break;
        }
    }
    // 计算当前环形缓冲区的可用数据量
    int data_volume = available(&rb);
    printf("当前缓冲区可用数据量:%d\n", data_volume);
    // 读取所有数据
    int read_data;
    while (1) {
        int ret = grb_get(&rb, &read_data);
        if (ret == 0) {
            printf("读取成功:%d (head=%d, tail=%d)\n", read_data, rb.head, rb.tail);
        } else {
            printf("读取失败,缓冲区为空\n");
            break; // 缓冲区为空,跳出循环
        }
    }
    // 释放动态内存
    grb_free(&rb);
    return 0;
}
#pragma once

#include "lib/types.h"

// from https://wiki.osdev.org/Inline_Assembly/Examples#I.2FO_access
static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %w1, %b0" : "=a"(ret) : "Nd"(port) : "memory");
    return ret;
}

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %b0, %w1" : : "a"(val), "Nd"(port) : "memory");
}

static inline uint16_t inw(uint16_t port) {
    uint16_t ret;
    __asm__ volatile ("inw %w1, %w0" : "=a"(ret) : "Nd"(port) : "memory");
    return ret;
}

static inline void outw(uint16_t port, uint16_t val) {
    __asm__ volatile ("outw %w0, %w1" : : "a"(val), "Nd"(port) : "memory");
}

static inline void io_wait() {
    outb(0x80, 0);
}

static inline uint8_t inb_wait(uint16_t port) {
    uint8_t ret = inb(port);
    io_wait();
    return ret;
}

static inline void outb_wait(uint16_t port, uint8_t val) {
    outb(port, val);
    io_wait();
}

static inline void halt() {
    while (1) {
        __asm__ volatile ("cli; hlt");
    }
}

static inline void hlt() {
    __asm__ volatile ("hlt");
}

static inline void enable_interrupts() {
    __asm__ volatile ("sti");
}

static inline void disable_interrupts() {
    __asm__ volatile ("cli");
}
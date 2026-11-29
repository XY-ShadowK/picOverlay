/*
time: 2026/10/14 22:26:42
*/
#pragma once
#ifndef _BUFFER_HPP_
#define _BUFFER_HPP_

#include "include/config.h"

#include <cstdint>
#include "zlib.h"

class Buffer {
public:
    size_t width;
    size_t height;
    Byte** rows;

    Buffer(size_t w = 0, size_t h = 0) : width(w), height(h), rows(nullptr) {
        reassign();
    }
    void reassignOnlyWidth() {
        if(!(width && height))
            return;
        if(rows[0])
            delete[] rows[0];
        Byte* raw = new Byte[height * width];
        for(int i = 0;i < height;i ++) {
            rows[i] = raw;
            raw += width;
        }
    }
    // void reassignOnlyHeight(size_t oldHeight) {
    //     Byte** temp = rows;
    //     rows = new Byte*[height];
    //     for(int i = 0;i < oldHeight;i ++)
    //         rows[i] = temp[i];
    //     for(int i = oldHeight;i < height;i ++)
    //         rows[i] = new Byte[width];
    //     delete[] temp;
    //     temp = nullptr;
    // }
    void reassign() {
        if(!height)
            return;
        Byte* pRaw = rows ? rows[0] : nullptr;
        delete[] rows;
        rows = new Byte*[height];
        rows[0] = pRaw;
        reassignOnlyWidth();
    }
    void resize(size_t w, size_t h) {
        if(w > width || h > height) {
            width = w;
            if(h > height) {
                height = h;
                reassign();
            }
            else reassignOnlyWidth();
            return;
        }
    }
};

#endif
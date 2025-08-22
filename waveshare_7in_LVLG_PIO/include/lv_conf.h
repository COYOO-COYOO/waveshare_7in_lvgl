/**
 * @file lv_conf.h
 * v8.3.9 配置文件
 *
 * LVGL 配置头文件
 */

/*
 * 复制本文件为 `lv_conf.h`
 * 1. 放在 `lvgl` 文件夹旁边
 * 2. 或放在其他任意位置，并：
 *    - 定义 `LV_CONF_INCLUDE_SIMPLE`
 *    - 添加该路径到 include 路径
 */

/* clang-format off */
#if 1 /*设置为 "1" 启用本文件内容*/


#ifndef LV_CONF_H
#define LV_CONF_H


#include <stdint.h>

/*====================
   颜色设置
 *====================*/

/*颜色深度: 1 (每像素1位), 8 (RGB332), 16 (RGB565), 32 (ARGB8888)*/
#define LV_COLOR_DEPTH 16

/*交换 RGB565 颜色的两个字节。如果显示屏是8位接口（如SPI）时有用*/
#define LV_COLOR_16_SWAP 0

/*启用在透明背景上绘制的功能。
 *如果使用 opa 和 transform_* 样式属性时需要。
 *也可用于 UI 叠加在其他层（如 OSD 菜单或视频播放器）时。*/
#define LV_COLOR_SCREEN_TRANSP 0

/*调整颜色混合函数的舍入方式。不同 GPU 可能混色算法不同。
 * 0: 向下取整, 64: x.75 起向上取整, 128: 一半起向上取整, 192: x.25 起向上取整, 254: 总是向上取整 */
#define LV_COLOR_MIX_ROUND_OFS 0

/*带有此颜色的图片像素将不会被绘制（色度键）*/
#define LV_COLOR_CHROMA_KEY lv_color_hex(0x00ff00)         /*纯绿色*/

/*=========================
   内存设置
 *=========================*/

/*1: 使用自定义 malloc/free，0: 使用内置的 `lv_mem_alloc()` 和 `lv_mem_free()`*/
#define LV_MEM_CUSTOM 0
/* 如果 LV_MEM_CUSTOM == 0，使用 LVGL 内置内存分配器 */
#if LV_MEM_CUSTOM == 0
    /*`lv_mem_alloc()` 可用的内存大小，单位字节 (>= 2kB)*/
    #define LV_MEM_SIZE (48U * 1024U)          /*[字节]*/

    /*为内存池设置一个地址，而不是分配为普通数组。也可以在外部 SRAM。*/
    #define LV_MEM_ADR 0     /*0: 不使用*/
    /*也可以给一个分配器函数用于 LVGL 获取内存池。例如 my_malloc*/
    #if LV_MEM_ADR == 0
        #undef LV_MEM_POOL_INCLUDE
        #undef LV_MEM_POOL_ALLOC
    #endif

/* 如果 LV_MEM_CUSTOM == 1，使用自定义内存分配器 */
#else       /*LV_MEM_CUSTOM*/
    #define LV_MEM_CUSTOM_INCLUDE <stdlib.h>   /*动态内存函数头文件*/
    #define LV_MEM_CUSTOM_ALLOC   malloc
    #define LV_MEM_CUSTOM_FREE    free
    #define LV_MEM_CUSTOM_REALLOC realloc
#endif     /*LV_MEM_CUSTOM*/

/*渲染和内部处理时使用的中间内存缓冲区数量。
 *如果缓冲区不足会看到错误日志。*/
#define LV_MEM_BUF_MAX_NUM 16

/*使用标准库的 `memcpy` 和 `memset`，而不是 LVGL 自己的实现。（可能更快，也可能没有区别）*/
#define LV_MEMCPY_MEMSET_STD 0

/*====================
   HAL 设置
 *====================*/

/*默认显示刷新周期。LVGL 会以此周期重绘变化区域*/
#define LV_DISP_DEF_REFR_PERIOD 20      /*[毫秒]*/

/*输入设备读取周期，单位毫秒*/
#define LV_INDEV_DEF_READ_PERIOD 15     /*[毫秒]*/

/*使用自定义 tick 源，返回已过的毫秒数。
 *这样就不需要手动调用 `lv_tick_inc()` 了*/
#define LV_TICK_CUSTOM 1
#if LV_TICK_CUSTOM
    #define LV_TICK_CUSTOM_INCLUDE "Arduino.h"         /*系统时间函数头文件*/
    #define LV_TICK_CUSTOM_SYS_TIME_EXPR (millis())    /*获取当前系统时间（毫秒）的表达式*/
    /*If using lvgl as ESP32 component*/
    // #define LV_TICK_CUSTOM_INCLUDE "esp_timer.h"
    // #define LV_TICK_CUSTOM_SYS_TIME_EXPR ((esp_timer_get_time() / 1000LL))
#endif   /*LV_TICK_CUSTOM*/

/*默认 DPI（每英寸像素数）。用于初始化控件大小、样式边距等默认尺寸。
 *(不是很重要，可以根据需要调整默认尺寸和间距)*/
#define LV_DPI_DEF 130     /*[像素/英寸]*/

/*=======================
 * 功能配置
 *=======================*/

/*-------------
 * 绘图
 *-----------*/

/*启用复杂绘图引擎。
 *用于绘制阴影、渐变、圆角、圆形、弧线、斜线、图像变换或任何蒙版*/
#define LV_DRAW_COMPLEX 1
#if LV_DRAW_COMPLEX != 0

    /*允许缓存一些阴影计算。
    *LV_SHADOW_CACHE_SIZE 是要缓存的最大阴影大小，其中阴影大小为 `shadow_width + radius`
    *缓存会占用 LV_SHADOW_CACHE_SIZE^2 大小的 RAM*/
    #define LV_SHADOW_CACHE_SIZE 0

    /* 设置最大缓存的圆形数据数量。
    * 保存 1/4 圆周用于抗锯齿
    * 每个圆使用 radius * 4 字节（最常用的半径会被保存）
    * 0: 禁用缓存 */
    #define LV_CIRCLE_CACHE_SIZE 4
#endif /*LV_DRAW_COMPLEX*/

/**
 * "简单图层"用于当控件的 `style_opa < 255` 时，将控件缓冲到图层中
 * 并以给定的不透明度作为图像进行混合。
 * 注意 `bg_opa`、`text_opa` 等不需要缓冲到图层中
 * 控件可以被缓冲成更小的块以避免使用大缓冲区。
 *
 * - LV_LAYER_SIMPLE_BUF_SIZE: [字节] 最佳目标缓冲区大小。LVGL 将尝试分配它
 * - LV_LAYER_SIMPLE_FALLBACK_BUF_SIZE: [字节] 当无法分配 `LV_LAYER_SIMPLE_BUF_SIZE` 时使用。
 *
 * 两个缓冲区大小都以字节为单位。
 * "变换图层"（使用 transform_angle/zoom 属性的地方）使用更大的缓冲区
 * 且不能分块绘制。因此这些设置仅影响带有不透明度的控件。
 */
#define LV_LAYER_SIMPLE_BUF_SIZE          (24 * 1024)
#define LV_LAYER_SIMPLE_FALLBACK_BUF_SIZE (3 * 1024)

/*默认图像缓存大小。图像缓存保持图像处于打开状态。
 *如果只使用内置图像格式，缓存没有真正的优势。（即如果没有添加新的图像解码器）
 *对于复杂的图像解码器（如PNG或JPG），缓存可以避免重复打开/解码图像。
 *但是，打开的图像可能会消耗额外的RAM。
 *0: 禁用缓存*/
#define LV_IMG_CACHE_DEF_SIZE 2

/*每个渐变允许的停止点数量。增加此值以允许更多停止点。
 *每增加一个停止点会增加 (sizeof(lv_color_t) + 1) 字节*/
#define LV_GRADIENT_MAX_STOPS 2

/*默认渐变缓冲区大小。
 *当LVGL计算渐变"映射"时，可以将它们保存到缓存中，以避免重复计算。
 *LV_GRAD_CACHE_DEF_SIZE设置此缓存的大小（字节）。
 *如果缓存太小，映射将仅在绘制需要时分配。
 *0表示不缓存。*/
#define LV_GRAD_CACHE_DEF_SIZE 0

/*允许对渐变进行抖动处理（在有限色深显示上实现视觉平滑的颜色渐变）
 *LV_DITHER_GRADIENT 意味着需要为对象的渲染表面分配一到两行额外空间
 *内存消耗增加量为（32位 * 对象宽度），如果使用误差扩散则再加上（24位 * 对象宽度）*/
#define LV_DITHER_GRADIENT 0
#if LV_DITHER_GRADIENT
    /*添加对误差扩散抖动的支持。
     *误差扩散抖动可以获得更好的视觉效果，但在绘制时会消耗更多的CPU和内存。
     *内存消耗增加量为（24位 * 对象宽度）*/
    #define LV_DITHER_ERROR_DIFFUSION 0
#endif

/*旋转操作分配的最大缓冲区大小。
 *仅当显示驱动中启用软件旋转时使用。*/
#define LV_DISP_ROT_MAX_BUF (10*1024)

/*-------------
 * GPU
 *-----------*/

/*使用Arm的2D加速库Arm-2D */
#define LV_USE_GPU_ARM2D 0

/*使用STM32的DMA2D（又名Chrom Art）GPU*/
#define LV_USE_GPU_STM32_DMA2D 0
#if LV_USE_GPU_STM32_DMA2D
    /*必须定义为目标处理器的CMSIS头文件路径
    例如："stm32f7xx.h"或"stm32f4xx.h"*/
    #define LV_GPU_DMA2D_CMSIS_INCLUDE
#endif

/*启用RA6M3 G2D GPU*/
#define LV_USE_GPU_RA6M3_G2D 0
#if LV_USE_GPU_RA6M3_G2D
    /*目标处理器的包含路径
    例如："hal_data.h"*/
    #define LV_GPU_RA6M3_G2D_INCLUDE "hal_data.h"
#endif

/*使用SWM341的DMA2D GPU*/
#define LV_USE_GPU_SWM341_DMA2D 0
#if LV_USE_GPU_SWM341_DMA2D
    #define LV_GPU_SWM341_DMA2D_INCLUDE "SWM341.h"
#endif

/*使用NXP的PXP GPU iMX RTxxx平台*/
#define LV_USE_GPU_NXP_PXP 0
#if LV_USE_GPU_NXP_PXP
    /*1: 为PXP添加默认的裸机和FreeRTOS中断处理例程(lv_gpu_nxp_pxp_osa.c)
    *   并在lv_init()期间自动调用lv_gpu_nxp_pxp_init()。注意，必须定义符号SDK_OS_FREE_RTOS
    *   才能使用FreeRTOS OSA，否则将选择裸机实现。
    *0: 必须在lv_init()之前手动调用lv_gpu_nxp_pxp_init()
    */
    #define LV_USE_GPU_NXP_PXP_AUTO_INIT 0
#endif

/*使用NXP的VG-Lite GPU iMX RTxxx平台*/
#define LV_USE_GPU_NXP_VG_LITE 0

/*使用SDL渲染器API*/
#define LV_USE_GPU_SDL 0
#if LV_USE_GPU_SDL
    #define LV_GPU_SDL_INCLUDE_PATH <SDL2/SDL.h>
/*纹理缓存大小，默认8MB*/
    #define LV_GPU_SDL_LRU_SIZE (1024 * 1024 * 8)
    /*用于遮罩绘制的自定义混合模式，如果需要链接旧版SDL2库请禁用*/
    #define LV_GPU_SDL_CUSTOM_BLEND_MODE (SDL_VERSION_ATLEAST(2, 0, 6))
#endif

/*-------------
 * 日志记录
 *-----------*/

/*启用日志模块*/
#define LV_USE_LOG 0
#if LV_USE_LOG

    /*设置日志级别：
    *LV_LOG_LEVEL_TRACE       详细信息日志
    *LV_LOG_LEVEL_INFO        重要事件日志
    *LV_LOG_LEVEL_WARN        有异常但不影响运行的日志
    *LV_LOG_LEVEL_ERROR       严重错误，系统可能崩溃
    *LV_LOG_LEVEL_USER        仅用户自定义日志
    *LV_LOG_LEVEL_NONE        不输出任何日志*/
    #define LV_LOG_LEVEL LV_LOG_LEVEL_WARN

    /*1: 使用 printf 打印日志；
    *0: 需通过 `lv_log_register_print_cb()` 注册回调*/
    #define LV_LOG_PRINTF 0

    /*是否在产生大量日志的模块中启用/禁用 LV_LOG_TRACE*/
    #define LV_LOG_TRACE_MEM        1
    #define LV_LOG_TRACE_TIMER      1
    #define LV_LOG_TRACE_INDEV      1
    #define LV_LOG_TRACE_DISP_REFR  1
    #define LV_LOG_TRACE_EVENT      1
    #define LV_LOG_TRACE_OBJ_CREATE 1
    #define LV_LOG_TRACE_LAYOUT     1
    #define LV_LOG_TRACE_ANIM       1

#endif  /*LV_USE_LOG*/

/*-------------
 * 断言
 *-----------*/

/*启用断言功能，如果操作失败或发现无效数据时触发。
 *如果启用了 LV_USE_LOG，失败时会打印错误信息*/
#define LV_USE_ASSERT_NULL          1   /*检查参数是否为 NULL。（非常快，推荐开启）*/
#define LV_USE_ASSERT_MALLOC        1   /*检查内存是否分配成功。（非常快，推荐开启）*/
#define LV_USE_ASSERT_STYLE         0   /*检查样式是否正确初始化。（非常快，推荐开启）*/
#define LV_USE_ASSERT_MEM_INTEGRITY 0   /*在关键操作后检查 `lv_mem` 的完整性。（较慢）*/
#define LV_USE_ASSERT_OBJ           0   /*检查对象的类型和存在性（如未被删除）。（较慢）*/

/*添加自定义断言处理函数，例如用于重启 MCU*/
#define LV_ASSERT_HANDLER_INCLUDE <stdint.h>
#define LV_ASSERT_HANDLER while(1);   /*默认处理为死循环*/

/*-------------
 * 其他
 *-----------*/

/*1: 显示 CPU 使用率和 FPS 计数*/
#define LV_USE_PERF_MONITOR 1
#if LV_USE_PERF_MONITOR
    #define LV_USE_PERF_MONITOR_POS LV_ALIGN_BOTTOM_RIGHT
#endif

/*1: 显示已用内存和内存碎片情况
 * 需要 LV_MEM_CUSTOM = 0*/
#define LV_USE_MEM_MONITOR 0
#if LV_USE_MEM_MONITOR
    #define LV_USE_MEM_MONITOR_POS LV_ALIGN_BOTTOM_LEFT
#endif

/*1: 在重绘区域上绘制随机彩色矩形*/
#define LV_USE_REFR_DEBUG 0

/*更改内置的(v)snprintf函数*/
#define LV_SPRINTF_CUSTOM 0
#if LV_SPRINTF_CUSTOM
    #define LV_SPRINTF_INCLUDE <stdio.h>
    #define lv_snprintf  snprintf
    #define lv_vsnprintf vsnprintf
#else   /*LV_SPRINTF_CUSTOM*/
    #define LV_SPRINTF_USE_FLOAT 0
#endif  /*LV_SPRINTF_CUSTOM*/

#define LV_USE_USER_DATA 1

/*垃圾回收器设置
 *当LVGL绑定到更高级别的语言且内存由该语言管理时使用*/
#define LV_ENABLE_GC 0
#if LV_ENABLE_GC != 0
    #define LV_GC_INCLUDE "gc.h"                           /*包含垃圾回收器相关内容*/
#endif /*LV_ENABLE_GC*/

/*=====================
 *  编译器设置
 *====================*/

/*大端系统请设置为 1*/
#define LV_BIG_ENDIAN_SYSTEM 0

/*为 `lv_tick_inc` 函数定义自定义属性*/
#define LV_ATTRIBUTE_TICK_INC

/*为 `lv_timer_handler` 函数定义自定义属性*/
#define LV_ATTRIBUTE_TIMER_HANDLER

/*为 `lv_disp_flush_ready` 函数定义自定义属性*/
#define LV_ATTRIBUTE_FLUSH_READY

/*缓冲区所需的对齐大小*/
#define LV_ATTRIBUTE_MEM_ALIGN_SIZE 1

/*用于需要内存对齐的地方（如 -Os 优化时数据可能不会自动对齐）。
 * 例如：__attribute__((aligned(4)))*/
#define LV_ATTRIBUTE_MEM_ALIGN

/*用于标记大型常量数组（如字体位图）的属性*/
#define LV_ATTRIBUTE_LARGE_CONST

/*声明大数组在 RAM 中的编译器前缀*/
#define LV_ATTRIBUTE_LARGE_RAM_ARRAY

/*将性能关键函数放入更快的存储器（如 RAM）*/
#define LV_ATTRIBUTE_FAST_MEM

/*用于 GPU 加速操作的变量前缀，通常需要放在 DMA 可访问的 RAM 区域*/
#define LV_ATTRIBUTE_DMA

/*将整数常量导出到绑定。此宏用于LV_<CONST>形式的常量，
 *这些常量也应出现在LVGL绑定API中，如Micropython。*/
#define LV_EXPORT_CONST_INT(int_value) struct _silence_gcc_warning /*默认值仅防止GCC警告*/

/*通过使用int32_t代替int16_t作为坐标，将默认的-32k..32k坐标范围扩展到-4M..4M*/
#define LV_USE_LARGE_COORD 0

/*==================
 *   字体使用
 *===================*/

/*Montserrat字体，包含ASCII范围和一些符号，使用bpp = 4
 *https://fonts.google.com/specimen/Montserrat*/
#define LV_FONT_MONTSERRAT_8  0
#define LV_FONT_MONTSERRAT_10 0
#define LV_FONT_MONTSERRAT_12 0
#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_16 0
#define LV_FONT_MONTSERRAT_18 0
#define LV_FONT_MONTSERRAT_20 1
#define LV_FONT_MONTSERRAT_22 0
#define LV_FONT_MONTSERRAT_24 0
#define LV_FONT_MONTSERRAT_26 0
#define LV_FONT_MONTSERRAT_28 0
#define LV_FONT_MONTSERRAT_30 1
#define LV_FONT_MONTSERRAT_32 0
#define LV_FONT_MONTSERRAT_34 0
#define LV_FONT_MONTSERRAT_36 0
#define LV_FONT_MONTSERRAT_38 0
#define LV_FONT_MONTSERRAT_40 0
#define LV_FONT_MONTSERRAT_42 0
#define LV_FONT_MONTSERRAT_44 0
#define LV_FONT_MONTSERRAT_46 0
#define LV_FONT_MONTSERRAT_48 0

/*演示特殊功能*/
#define LV_FONT_MONTSERRAT_12_SUBPX      0
#define LV_FONT_MONTSERRAT_28_COMPRESSED 0  /*每像素位数 = 3*/
#define LV_FONT_DEJAVU_16_PERSIAN_HEBREW 0  /*希伯来语、阿拉伯语、波斯语字母及其所有形式*/
#define LV_FONT_SIMSUN_16_CJK            0  /*1000个最常用的CJK部首*/

/*像素级完美的等宽字体*/
#define LV_FONT_UNSCII_8  0
#define LV_FONT_UNSCII_16 0

/*可以在此处声明自定义字体。
 *您也可以将这些字体用作默认字体，它们将全局可用。
 *例如 #define LV_FONT_CUSTOM_DECLARE   LV_FONT_DECLARE(my_font_1) LV_FONT_DECLARE(my_font_2)*/
#define LV_FONT_CUSTOM_DECLARE

/*始终设置默认字体*/
#define LV_FONT_DEFAULT &lv_font_montserrat_14

/*启用处理大字体和/或包含大量字符的字体。
 *限制取决于字体大小、字体样式和每像素位数。
 *如果字体需要它，将触发编译器错误。*/
#define LV_FONT_FMT_TXT_LARGE 1

/*Enables/disables support for compressed fonts.*/
#define LV_USE_FONT_COMPRESSED 0

/*Enable subpixel rendering*/
#define LV_USE_FONT_SUBPX 0
#if LV_USE_FONT_SUBPX
    /*Set the pixel order of the display. Physical order of RGB channels. Doesn't matter with "normal" fonts.*/
    #define LV_FONT_SUBPX_BGR 0  /*0: RGB; 1:BGR order*/
#endif

/*Enable drawing placeholders when glyph dsc is not found*/
#define LV_USE_FONT_PLACEHOLDER 1

/*=================
 *  TEXT SETTINGS
 *=================*/

/**
 * Select a character encoding for strings.
 * Your IDE or editor should have the same character encoding
 * - LV_TXT_ENC_UTF8
 * - LV_TXT_ENC_ASCII
 */
#define LV_TXT_ENC LV_TXT_ENC_UTF8

/*Can break (wrap) texts on these chars*/
#define LV_TXT_BREAK_CHARS " ,.;:-_"

/*If a word is at least this long, will break wherever "prettiest"
 *To disable, set to a value <= 0*/
#define LV_TXT_LINE_BREAK_LONG_LEN 0

/*Minimum number of characters in a long word to put on a line before a break.
 *Depends on LV_TXT_LINE_BREAK_LONG_LEN.*/
#define LV_TXT_LINE_BREAK_LONG_PRE_MIN_LEN 3

/*换行后长单词中要放在一行上的最小字符数。
 *依赖于LV_TXT_LINE_BREAK_LONG_LEN。*/
#define LV_TXT_LINE_BREAK_LONG_POST_MIN_LEN 3

/*用于指示文本重新着色的控制字符。*/
#define LV_TXT_COLOR_CMD "#"

/*支持双向文本。允许混合从左到右和从右到左的文本。
 *方向将根据Unicode双向算法处理：
 *https://www.w3.org/International/articles/inline-bidi-markup/uba-basics*/
#define LV_USE_BIDI 0
#if LV_USE_BIDI
    /*设置默认方向。支持的值：
    *`LV_BASE_DIR_LTR` 从左到右
    *`LV_BASE_DIR_RTL` 从右到左
    *`LV_BASE_DIR_AUTO` 检测文本的基础方向*/
    #define LV_BIDI_BASE_DIR_DEF LV_BASE_DIR_AUTO
#endif

/*启用阿拉伯语/波斯语处理
 *在这些语言中，字符应根据其在文本中的位置替换为其他形式*/
#define LV_USE_ARABIC_PERSIAN_CHARS 0

/*==================
 *  WIDGET USAGE
 *================*/

/*小部件的文档：https://docs.lvgl.io/latest/en/html/widgets/index.html*/

#define LV_USE_ARC        1

#define LV_USE_BAR        1

#define LV_USE_BTN        1

#define LV_USE_BTNMATRIX  1

#define LV_USE_CANVAS     1

#define LV_USE_CHECKBOX   1

#define LV_USE_DROPDOWN   1   /*Requires: lv_label*/

#define LV_USE_IMG        1   /*Requires: lv_label*/

#define LV_USE_LABEL      1
#if LV_USE_LABEL
    #define LV_LABEL_TEXT_SELECTION 1 /*启用标签文本的选择*/
    #define LV_LABEL_LONG_TXT_HINT 1  /*在标签中存储一些额外信息以加速绘制非常长的文本*/
#endif

#define LV_USE_LINE       1

#define LV_USE_ROLLER     1   /*需要：lv_label*/
#if LV_USE_ROLLER
    #define LV_ROLLER_INF_PAGES 7 /*当滚动条无限时的额外“页”数*/
#endif

#define LV_USE_SLIDER     1   /*Requires: lv_bar*/

#define LV_USE_SWITCH     1

#define LV_USE_TEXTAREA   1   /*需要：lv_label*/
#if LV_USE_TEXTAREA != 0
    #define LV_TEXTAREA_DEF_PWD_SHOW_TIME 1500    /*毫秒*/
#endif

#define LV_USE_TABLE      1

/*==================
 * EXTRA COMPONENTS
 *==================*/

/*-----------
 * 小部件
 *----------*/
#define LV_USE_ANIMIMG    1

#define LV_USE_CALENDAR   1
#if LV_USE_CALENDAR
    #define LV_CALENDAR_WEEK_STARTS_MONDAY 0
    #if LV_CALENDAR_WEEK_STARTS_MONDAY
        #define LV_CALENDAR_DEFAULT_DAY_NAMES {"Mo", "Tu", "We", "Th", "Fr", "Sa", "Su"}
    #else
        #define LV_CALENDAR_DEFAULT_DAY_NAMES {"Su", "Mo", "Tu", "We", "Th", "Fr", "Sa"}
    #endif

    #define LV_CALENDAR_DEFAULT_MONTH_NAMES {"一月", "二月", "三月",  "四月", "五月",  "六月", "七月", "八月", "九月", "十月", "十一月", "十二月"}
    #define LV_USE_CALENDAR_HEADER_ARROW 1
    #define LV_USE_CALENDAR_HEADER_DROPDOWN 1
#endif  /*LV_USE_CALENDAR*/

#define LV_USE_CHART      1

#define LV_USE_COLORWHEEL 1

#define LV_USE_IMGBTN     1

#define LV_USE_KEYBOARD   1

#define LV_USE_LED        1

#define LV_USE_LIST       1

#define LV_USE_MENU       1

#define LV_USE_METER      1

#define LV_USE_MSGBOX     1

#define LV_USE_SPAN       1
#if LV_USE_SPAN
    /*A line text can contain maximum num of span descriptor */
    #define LV_SPAN_SNIPPET_STACK_SIZE 64
#endif

#define LV_USE_SPINBOX    1

#define LV_USE_SPINNER    1

#define LV_USE_TABVIEW    1

#define LV_USE_TILEVIEW   1

#define LV_USE_WIN        1

/*-----------
 * Themes
 *----------*/

/*A simple, impressive and very complete theme*/
#define LV_USE_THEME_DEFAULT 1
#if LV_USE_THEME_DEFAULT

    /*0: Light mode; 1: Dark mode*/
    #define LV_THEME_DEFAULT_DARK 0

    /*1: Enable grow on press*/
    #define LV_THEME_DEFAULT_GROW 1

    /*Default transition time in [ms]*/
    #define LV_THEME_DEFAULT_TRANSITION_TIME 80
#endif /*LV_USE_THEME_DEFAULT*/

/*A very simple theme that is a good starting point for a custom theme*/
#define LV_USE_THEME_BASIC 1

/*为单色显示屏设计的主题*/
#define LV_USE_THEME_MONO 1

/*-----------
 * 布局
 *----------*/

/*类似 CSS Flexbox 的布局*/
#define LV_USE_FLEX 1

/*类似 CSS Grid 的布局*/
#define LV_USE_GRID 1

/*---------------------
 * 第三方库
 *--------------------*/

/*常用 API 的文件系统接口*/

/*fopen, fread 等标准 C 文件 API*/
#define LV_USE_FS_STDIO 0
#if LV_USE_FS_STDIO
    #define LV_FS_STDIO_LETTER '\0'     /*设置盘符（如 'A'）*/
    #define LV_FS_STDIO_PATH ""         /*设置工作目录，文件/目录路径会追加到此目录后*/
    #define LV_FS_STDIO_CACHE_SIZE 0    /*>0 时缓存 lv_fs_read() 的字节数*/
#endif

/*open, read 等 POSIX 文件 API*/
#define LV_USE_FS_POSIX 0
#if LV_USE_FS_POSIX
    #define LV_FS_POSIX_LETTER '\0'     /*设置盘符（如 'A'）*/
    #define LV_FS_POSIX_PATH ""         /*设置工作目录，文件/目录路径会追加到此目录后*/
    #define LV_FS_POSIX_CACHE_SIZE 0    /*>0 时缓存 lv_fs_read() 的字节数*/
#endif

/*CreateFile, ReadFile 等 Win32 文件 API*/
#define LV_USE_FS_WIN32 0
#if LV_USE_FS_WIN32
    #define LV_FS_WIN32_LETTER '\0'     /*设置盘符（如 'A'）*/
    #define LV_FS_WIN32_PATH ""         /*设置工作目录，文件/目录路径会追加到此目录后*/
    #define LV_FS_WIN32_CACHE_SIZE 0    /*>0 时缓存 lv_fs_read() 的字节数*/
#endif

/*FATFS 文件系统 API（需单独添加），使用 f_open, f_read 等*/
#define LV_USE_FS_FATFS 0
#if LV_USE_FS_FATFS
    #define LV_FS_FATFS_LETTER '\0'     /*设置盘符（如 'A'）*/
    #define LV_FS_FATFS_CACHE_SIZE 0    /*>0 时缓存 lv_fs_read() 的字节数*/
#endif

/*PNG 解码库*/
#define LV_USE_PNG 0

/*BMP 解码库*/
#define LV_USE_BMP 0

/* JPG + 分割 JPG 解码库。
 * 分割 JPG 是为嵌入式系统优化的自定义格式。 */
#define LV_USE_SJPG 0

/*GIF 解码库*/
#define LV_USE_GIF 1

/*二维码库*/
#define LV_USE_QRCODE 1

/*FreeType 字体库*/
#define LV_USE_FREETYPE 0
#if LV_USE_FREETYPE
    /*FreeType 用于缓存字符的内存大小 [字节]（-1: 不缓存）*/
    #define LV_FREETYPE_CACHE_SIZE (16 * 1024)
    #if LV_FREETYPE_CACHE_SIZE >= 0
        /* 1: 位图缓存使用 sbit cache，0: 位图缓存使用 image cache。 */
        /* sbit cache: 对小字体（<256）更省内存 */
        /* 字体大小>=256时必须用 image cache */
        #define LV_FREETYPE_SBIT_CACHE 0
        /*此缓存实例管理的最大 FT_Face/FT_Size 数量。*/
        /* (0: 使用系统默认) */
        #define LV_FREETYPE_CACHE_FT_FACES 0
        #define LV_FREETYPE_CACHE_FT_SIZES 0
    #endif
#endif

/*Rlottie 动画库*/
#define LV_USE_RLOTTIE 0

/*FFmpeg 图像解码和视频播放库
 *支持所有主流图像格式，启用后请勿再启用其它图像解码器*/
#define LV_USE_FFMPEG 0
#if LV_USE_FFMPEG
    /*将输入信息输出到 stderr*/
    #define LV_FFMPEG_DUMP_FORMAT 0
#endif

/*-----------
 * 其它
 *----------*/

/*1: 启用对象快照 API*/
#define LV_USE_SNAPSHOT 0

/*1: 启用 Monkey 测试*/
#define LV_USE_MONKEY 0

/*1: 启用网格导航*/
#define LV_USE_GRIDNAV 0

/*1: 启用 lv_obj 分片功能*/
#define LV_USE_FRAGMENT 0

/*1: 支持在 label 或 span 控件中用图片做字体*/
#define LV_USE_IMGFONT 0

/*1: 启用发布-订阅消息系统*/
#define LV_USE_MSG 0

/*1: 启用拼音输入法*/
/*需要：lv_keyboard*/
#define LV_USE_IME_PINYIN 0
#if LV_USE_IME_PINYIN
    /*1: 使用默认词库*/
    /*如果不使用默认词库，记得设置词库后再用 `lv_ime_pinyin`*/
    #define LV_IME_PINYIN_USE_DEFAULT_DICT 1
    /*设置候选面板最大显示数量*/
    /*需根据屏幕大小调整*/
    #define LV_IME_PINYIN_CAND_TEXT_NUM 6

    /*使用九宫格输入*/
    #define LV_IME_PINYIN_USE_K9_MODE      1
    #if LV_IME_PINYIN_USE_K9_MODE == 1
        #define LV_IME_PINYIN_K9_CAND_TEXT_NUM 3
    #endif // LV_IME_PINYIN_USE_K9_MODE
#endif

/*==================
* 示例
*==================*/

/*启用 LVGL 示例代码的编译*/
#define LV_BUILD_EXAMPLES 1

/*===================
 * DEMO 示例
 ====================*/

/*显示一些控件。可能需要增大 `LV_MEM_SIZE` */
#define LV_USE_DEMO_WIDGETS 0
#if LV_USE_DEMO_WIDGETS
#define LV_DEMO_WIDGETS_SLIDESHOW 0
#endif

/*演示编码器和键盘的用法*/
#define LV_USE_DEMO_KEYPAD_AND_ENCODER 0

/*系统性能基准测试*/
#define LV_USE_DEMO_BENCHMARK 0
#if LV_USE_DEMO_BENCHMARK
/*使用 RGB565A8 图片（16位色深），而不是 ARGB8565*/
#define LV_DEMO_BENCHMARK_RGB565A8 0
#endif

/*LVGL 压力测试*/
#define LV_USE_DEMO_STRESS 0

/*音乐播放器演示*/
#define LV_USE_DEMO_MUSIC 0
#if LV_USE_DEMO_MUSIC
    #define LV_DEMO_MUSIC_SQUARE    0
    #define LV_DEMO_MUSIC_LANDSCAPE 0
    #define LV_DEMO_MUSIC_ROUND     0
    #define LV_DEMO_MUSIC_LARGE     0
    #define LV_DEMO_MUSIC_AUTO_PLAY 0
#endif

/*--END OF LV_CONF_H--*/

#endif /*LV_CONF_H*/

#endif /*End of "Content enable"*/

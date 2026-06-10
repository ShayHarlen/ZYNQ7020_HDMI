
/**
  ******************************************************************************
  * @file    main.c
  * @author  fire
  * @version V1.0
  * @date    2021-xx-xx
  * @brief   vdma驱动hdmi显示实验
  ******************************************************************************
  * @attention
  *
  * 实验平台:野火 zynq 开发板
  * 官网： http://www.embedfire.com
  * 论坛： http://www.firebbs.cn
  * 淘宝： https://yehuosm.tmall.com
  * 邮箱： embedfire@embedfire.com
  * github主页：https://github.com/Embedfire
  *
  ******************************************************************************
  */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "xil_types.h"
#include "xil_cache.h"
#include "xparameters.h"
#include "xaxivdma.h"
#include "xaxivdma_i.h"
#include "vdma_api/vdma_api.h"
#include "display_ctrl/display_ctrl.h"

#define CLOCK_ADDR       XPAR_AXI_DYNCLK_0_BASEADDR  //时钟地址
#define VDMA_DEVICE_ID   XPAR_AXIVDMA_0_DEVICE_ID    //VDMA器件ID
#define XVTC_DEVICE_ID   XPAR_VTC_0_DEVICE_ID        //VTC器件ID

void HDMI_Show( u32 width, u32 height);

u8 red = 1;
u8 greed = 2;
u8 blue = 3;

XAxiVdma     Vdma;
DisplayCtrl  Dispctrl;
VideoMode    VIDEO_Mode;

/*缓冲内存基地址*/
unsigned int const FB_Base = (XPAR_PS7_DDR_0_S_AXI_BASEADDR + 0x1000000);

int main(void)
{
    printf("HDMI_COLORBAR TEST!\r\n");
    //lcd_mode.h可以更换分辨率
    VIDEO_Mode = VMODE_1024x600;
    //配置lcd参数
    run_vdma_frame_buffer(&Vdma, VDMA_DEVICE_ID, VIDEO_Mode.width,
            VIDEO_Mode.height, FB_Base,0, 0,ONLY_READ);
    //初始化Display
    DisplayInitialize(&Dispctrl, XVTC_DEVICE_ID, CLOCK_ADDR);
    DisplaySetMode(&Dispctrl, &VIDEO_Mode); //设置lcd参数
    DisplayStart(&Dispctrl); //开启
    /*hdmi显示彩条*/
    HDMI_Show(VIDEO_Mode.width,VIDEO_Mode.height);
    return 0;
}

//填充函数
void HDMI_Show(u32 width, u32 height)
{
    u32 count;
    u8 *frame = (u8*)FB_Base;

    for (count = 0; count < (width * height)*3; count += 3) {
        if (count >=0 && count < height*width) {
            frame[count + 0] = 0x00;
            frame[count + 1] = 0x00;
            frame[count + 2] = 0XFF;
        }
        else if (count >= height*width && count < height*width*2) {
            frame[count + 0] = 0x00;
            frame[count + 1] = 0xFF;
            frame[count + 2] = 0X00;
        }
        else {
            frame[count + 0] = 0xFF;
            frame[count + 1] = 0x00;
            frame[count + 2] = 0X00;
        }
    }
    Xil_DCacheFlush();     //更新Cache
}







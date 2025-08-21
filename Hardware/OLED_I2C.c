/*
 *
 * Function List:
 *	1. void I2C_Configuration(void) -- 配置CPU的硬件I2C
 * 2. void I2C_WriteByte(uint8_t addr,uint8_t data) -- 向寄存器地址写一个byte的数据
 * 3. void WriteCmd(unsigned char I2C_Command) -- 写命令
 * 4. void WriteDat(unsigned char I2C_Data) -- 写数据
 * 5. void OLED_Init(void) -- OLED屏初始化
 * 6. void OLED_SetPos(unsigned char x, unsigned char y) -- 设置起始点坐标
 * 7. void OLED_Fill(unsigned char fill_Data) -- 全屏填充
 * 8. void OLED_CLS(void) -- 清屏
 * 9. void OLED_ON(void) -- 唤醒
 * 10. void OLED_OFF(void) -- 睡眠
 * 11. void OLED_ShowStr(unsigned char x, unsigned char y, unsigned char ch[], unsigned char TextSize) -- 显示字符串(字体大小有6*8和8*16两种)
 * 12. void OLED_ShowCN(unsigned char x, unsigned char y, unsigned char N) -- 显示中文(中文需要先取模，然后放到codetab.h中)
 * 13. void OLED_DrawBMP(unsigned char x0,unsigned char y0,unsigned char x1,unsigned char y1,unsigned char BMP[]) -- BMP图片
 *
 *************************************************************************************/

#include "OLED_I2C.h"
#include "Delay.h"
#include "codetab.h"

void I2C_Configuration(void)
{
	I2C_InitTypeDef I2C_InitStructure;
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

	/*STM32F103C8T6芯片的硬件I2C: PB6 -- SCL; PB7 -- SDA */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7; ///////////////////////
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD; // I2C必须开漏输出
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	I2C_DeInit(I2C1); // 使用I2C1
	I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
	I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
	I2C_InitStructure.I2C_OwnAddress1 = 0x30; // 主机的I2C地址,随便写的
	I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
	I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
	I2C_InitStructure.I2C_ClockSpeed = 400000; // 400K

	I2C_Cmd(I2C1, ENABLE);
	I2C_Init(I2C1, &I2C_InitStructure);
}

void I2C_WriteByte(uint8_t addr, uint8_t data)
{
	while (I2C_GetFlagStatus(I2C1, I2C_FLAG_BUSY))
		;

	I2C_GenerateSTART(I2C1, ENABLE); // 开启I2C1
	while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT))
		; /*EV5,主模式*/

	I2C_Send7bitAddress(I2C1, OLED_ADDRESS, I2C_Direction_Transmitter); // 器件地址 -- 默认0x78
	while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED))
		;

	I2C_SendData(I2C1, addr); // 寄存器地址
	while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED))
		;

	I2C_SendData(I2C1, data); // 发送数据
	while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED))
		;

	I2C_GenerateSTOP(I2C1, ENABLE); // 关闭I2C1总线
}

void WriteCmd(unsigned char I2C_Command) // 写命令
{
	I2C_WriteByte(0x00, I2C_Command);
}

void WriteDat(unsigned char I2C_Data) // 写数据
{
	I2C_WriteByte(0x40, I2C_Data);
}
void OLED_CLS(void) // 清屏
{
	OLED_Fill(0x00);
}
void OLED_Init(void)
{
	I2C_Configuration();
	Delay_ms(100); // 这里的延时很重要

	WriteCmd(0xAE); // display off
	WriteCmd(0x20); // Set Memory Addressing Mode
	WriteCmd(0x10); // 00,Horizontal Addressing Mode;01,Vertical Addressing Mode;10,Page Addressing Mode (RESET);11,Invalid
	WriteCmd(0xb0); // Set Page Start Address for Page Addressing Mode,0-7
	WriteCmd(0xc8); // Set COM Output Scan Direction     ***************c0上下翻转********************/
	WriteCmd(0x00); //---set low column address
	WriteCmd(0x10); //---set high column address
	WriteCmd(0x40); //--set start line address
	WriteCmd(0x81); //--set contrast control register
	WriteCmd(0xff); // 亮度调节 0x00~0xff
	WriteCmd(0xa1); //--set segment re-map 0 to 127      ***************a0左右翻转**********************/
	WriteCmd(0xa6); //--set normal display
	WriteCmd(0xa8); //--set multiplex ratio(1 to 64)
	WriteCmd(0x3F); // 0.96
	// WriteCmd(0x1F);//0.91
	WriteCmd(0xa4); // 0xa4,Output follows RAM content;0xa5,Output ignores RAM content
	WriteCmd(0xd3); //-set display offset
	WriteCmd(0x00); //-not offset
	WriteCmd(0xd5); //--set display clock divide ratio/oscillator frequency
	WriteCmd(0xf0); //--set divide ratio
	WriteCmd(0xd9); //--set pre-charge period
	WriteCmd(0x22); //
	WriteCmd(0xda); //--set com pins hardware configuration
	WriteCmd(0x12); // 0.96
	// WriteCmd(0x02);//0.91
	WriteCmd(0xdb); //--set vcomh
	WriteCmd(0x20); // 0x20,0.77xVcc
	WriteCmd(0x8d); //--set DC-DC enable
	WriteCmd(0x14); //
	WriteCmd(0xaf); //--turn on oled panel
	OLED_CLS();
}

void OLED_SetPos(unsigned char x, unsigned char y) // 设置起始点坐标
{
	WriteCmd(0xb0 + y);
	WriteCmd(((x & 0xf0) >> 4) | 0x10);
	WriteCmd((x & 0x0f) | 0x01);
}

void OLED_Fill(unsigned char fill_Data) // 全屏填充
{
	unsigned char m, n;
	for (m = 0; m < 8; m++)
	{
		WriteCmd(0xb0 + m); // page0-page1
		WriteCmd(0x00);		// low column start address
		WriteCmd(0x10);		// high column start address
		for (n = 0; n < 128; n++)
		{
			WriteDat(fill_Data);
		}
	}
}

//--------------------------------------------------------------
// Prototype      : void OLED_ON(void)
// Calls          :
// Parameters     : none
// Description    : 将OLED从休眠中唤醒
//--------------------------------------------------------------
void OLED_ON(void)
{
	WriteCmd(0X8D); // 设置电荷泵
	WriteCmd(0X14); // 开启电荷泵
	WriteCmd(0XAF); // OLED唤醒
}

//--------------------------------------------------------------
// Prototype      : void OLED_OFF(void)
// Calls          :
// Parameters     : none
// Description    : 让OLED休眠 -- 休眠模式下,OLED功耗不到10uA
//--------------------------------------------------------------
void OLED_OFF(void)
{
	WriteCmd(0X8D); // 设置电荷泵
	WriteCmd(0X10); // 关闭电荷泵
	WriteCmd(0XAE); // OLED休眠
}
//--------------------------------------------------------------
/// @brief OLED显示一个字符
/// @param x x 0~127
/// @param y y 0~7
/// @param ch 要显示的字符
/// @param TextSize 字符大小(1:6*8 ; 2:8*16)
//--------------------------------------------------------------
void OLED_ShowChar(unsigned char x, unsigned char y, char ch, unsigned char TextSize)
{
	char c = 0, i = 0;
	switch (TextSize)
	{
	case 1:
	{
		c = ch - 32;
		OLED_SetPos(x, y);
		for (i = 0; i < 6; i++)
			WriteDat(F6x8[c][i]);
	}
	break;
	case 2:
	{

		c = ch - 32;
		OLED_SetPos(x, y);
		for (i = 0; i < 8; i++)
			WriteDat(F8X16[c * 16 + i]);
		OLED_SetPos(x, y + 1);
		for (i = 0; i < 8; i++)
			WriteDat(F8X16[c * 16 + i + 8]);
	}
	break;
	}
}
/// @brief 滚屏
/// @param start_page 起始页
/// @param end_page  结束页
/// @param scroll_offset 垂直滚动偏移量
/// @param frame 速度
/// @param dir 方向 1：右 , 0：左
/// @param hor 水平 1：开启 , 0：关闭
void OLED_Inside_Ver_Hor_Sroll(uint8_t start_page, uint8_t end_page, uint8_t scroll_offset, Roll_Frame frame, uint8_t dir, uint8_t hor)
{

	WriteCmd(0x2E);
	// 选择要作用的行(0~63)【除去这个范围的行，其余全都是水平移动--若开启】
	// 垂直滚动的区域将会发生在被选用的区域
	WriteCmd(0xA3); // 选择行区域命令
	WriteCmd(0);	// 第0行开始
	WriteCmd(0x3F); // 第63行结束

	// 1是垂直水平向右滚动，0是垂直水平向左滚动
	WriteCmd(dir ? 0x29 : 0x2A);

	// 虚拟字节(最低为1，水平滚动开启)
	WriteCmd(0x01);

	// 水平滚动的区域将会发生在被选用的区域
	WriteCmd(start_page & 0x07);	// 起始页 0
	WriteCmd(frame & 0x07);			// 滚动时间间隔
	WriteCmd(end_page & 0x07);		// 终止页 7
	WriteCmd(scroll_offset & 0x07); // 垂直滚动偏移量

	// 选择要作用的列【除去这个范围的列，其余全都是垂直移动--若开启】
	// 水平滚动的区域将会发生在被选用的区域
	WriteCmd(0x00);				 // 第0列开始
	WriteCmd(hor ? 0x7F : 0x00); // 第127列结束
}
void open_Sroll(void)
{
	WriteCmd(0x2F); // 开启滚动
}

//---------------------------------------------------------
/**
 * @brief  OLED次方函数
 * @retval 返回值等于X的Y次方
 */
//---------------------------------------------------------
uint32_t
OLED_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;
	while (Y--)
	{
		Result *= X;
	}
	return Result;
}
//--------------------------------------------------------------------------------------------
/// @brief
/// @param x 0~127
/// @param y 0~7
/// @param Number
/// @param Length
/// @param TextSize 字符大小(1:6*8 ; 2:8*16)
//--------------------------------------------------------------------------------------------
void OLED_ShowNum(uint8_t x, uint8_t y, uint32_t Number, uint8_t Length, uint16_t TextSize)
{
	uint8_t i;
	for (i = 0; i < Length; i++)
	{
		OLED_ShowChar(x + 8 * i, y, Number / OLED_Pow(10, Length - i - 1) % 10 + '0', TextSize);
	}
}
//--------------------------------------------------------------------------------------------
// @brief
/// @param x 0~127
/// @param y 0~7
/// @param Number
/// @param Length
/// @param TextSize 字符大小(1:6*8 ; 2:8*16)
//--------------------------------------------------------------------------------------------
void OLED_ShowSignedNum(uint8_t x, uint8_t y, int32_t Number, uint8_t Length, uint16_t TextSize)
{
	uint8_t i;
	uint32_t Number1;
	if (Number >= 0)
	{
		OLED_ShowChar(x, y, '+', TextSize);
		Number1 = Number;
	}
	else
	{
		OLED_ShowChar(x, y, '-', TextSize);
		Number1 = -Number;
	}
	for (i = 0; i < Length; i++)
	{
		OLED_ShowChar(x + 8 * (i + 1), y, Number1 / OLED_Pow(10, Length - i - 1) % 10 + '0', TextSize);
	}
}
//--------------------------------------------------------------------------------------------
/// @brief OLED显示数字（十六进制，正数）
/// @param x 0~127
/// @param y 0~7
/// @param Number 范围：0~0xFFFFFFFF
/// @param Length 范围：1~8
/// @param TextSize 字符大小(1:6*8 ; 2:8*16)
//--------------------------------------------------------------------------------------------
void OLED_ShowHexNum(uint8_t x, uint8_t y, uint32_t Number, uint8_t Length, uint16_t TextSize)
{
	uint8_t i, SingleNumber;
	for (i = 0; i < Length; i++)
	{
		SingleNumber = Number / OLED_Pow(16, Length - i - 1) % 16;
		if (SingleNumber < 10)
		{
			OLED_ShowChar(8 * (x + i), y, SingleNumber + '0', TextSize);
		}
		else
		{
			OLED_ShowChar(x + 8 * i, y, SingleNumber - 10 + 'A', TextSize);
		}
	}
}
//--------------------------------------------------------------------------------------------
/// @brief OLED显示数字（二进制，正数）
/// @param x 0~127
/// @param y 0~7
/// @param Number 显示的数字，范围：0~1111 1111 1111 1111
/// @param Length 要显示数字的长度，范围：1~16
/// @param TextSize 字符大小(1:6*8 ; 2:8*16)
//--------------------------------------------------------------------------------------------
void OLED_ShowBinNum(uint8_t x, uint8_t y, uint32_t Number, uint8_t Length, uint8_t TextSize)
{
	uint8_t i;
	for (i = 0; i < Length; i++)
	{
		OLED_ShowChar(x + 8 * i, y, Number / OLED_Pow(2, Length - i - 1) % 2 + '0', TextSize);
	}
}
//--------------------------------------------------------------
// Prototype      : void OLED_ShowChar(unsigned char x, unsigned char y, unsigned char ch[], unsigned char TextSize)
// Calls          :
// Parameters     : x,y -- 起始点坐标(x:0~127, y:0~7); ch[] -- 要显示的字符串; TextSize -- 字符大小(1:6*8 ; 2:8*16)
// Description    : 显示codetab.h中的ASCII字符,有6*8和8*16可选择
//--------------------------------------------------------------
void OLED_ShowStr(unsigned char x, unsigned char y, char ch[], unsigned char TextSize)
{
	char c = 0, i = 0, j = 0;
	switch (TextSize)
	{
	case 1:
	{
		while (ch[j] != '\0')
		{
			c = ch[j] - 32;
			if (x > 126)
			{
				x = 0;
				y++;
			}
			OLED_SetPos(x, y);
			for (i = 0; i < 6; i++)
				WriteDat(F6x8[c][i]);
			x += 6;
			j++;
		}
	}
	break;
	case 2:
	{
		while (ch[j] != '\0')
		{
			c = ch[j] - 32;
			if (x > 120)
			{
				x = 0;
				y += 2;
			}
			OLED_SetPos(x, y);
			for (i = 0; i < 8; i++)
				WriteDat(F8X16[c * 16 + i]);
			OLED_SetPos(x, y + 1);
			for (i = 0; i < 8; i++)
				WriteDat(F8X16[c * 16 + i + 8]);
			x += 8;
			j++;
		}
	}
	break;
	}
}

//--------------------------------------------------------------
// Prototype      : void OLED_ShowCN(unsigned char x, unsigned char y, unsigned char N)
// Calls          :
// Parameters     : x,y -- 起始点坐标(x:0~127, y:0~7); N:汉字在codetab.h中的索引
// Description    : 显示codetab.h中的汉字,16*16点阵
//--------------------------------------------------------------
void OLED_ShowCN(unsigned char x, unsigned char y, unsigned char N)
{
	unsigned char wm = 0;
	unsigned int adder = 32 * N;
	OLED_SetPos(x, y);
	for (wm = 0; wm < 16; wm++)
	{
		WriteDat(F16x16[adder]);
		adder += 1;
	}
	OLED_SetPos(x, y + 1);
	for (wm = 0; wm < 16; wm++)
	{
		WriteDat(F16x16[adder]);
		adder += 1;
	}
}

//--------------------------------------------------------------
// Prototype      : void OLED_DrawBMP(unsigned char x0,unsigned char y0,unsigned char x1,unsigned char y1,unsigned char BMP[]);
// Calls          :
// Parameters     : x0,y0 -- 起始点坐标(x0:0~127, y0:0~7); x1,y1 -- 起点对角线(结束点)的坐标(x1:1~128,y1:1~8)
// Description    : 显示BMP位图
//--------------------------------------------------------------
void OLED_DrawBMP(unsigned char x0, unsigned char y0, unsigned char x1, unsigned char y1, unsigned char BMP[])
{
	unsigned int j = 0;
	unsigned char x, y;

	if (y1 % 8 == 0)
		y = y1 / 8;
	else
		y = y1 / 8 + 1;
	for (y = y0; y < y1; y++)
	{
		OLED_SetPos(x0, y);
		for (x = x0; x < x1; x++)
		{
			WriteDat(BMP[j++]);
		}
	}
}

/*************************************************************************************/

/// @brief 显示中文
/// @param x 0-127
/// @param y 0-6(7)
/// @param s 汉字
void OLED_Showchinese16(uint8_t x, uint8_t y, char *s)
{
	uint16_t num;
	num = sizeof(CN16) / sizeof(CN16x16);
	int i, j;
	for (i = 0; i < num; i++)
	{
		if (CN16[i].Index[0] == *s && CN16[i].Index[1] == *(s + 1) && CN16[i].Index[2] == *(s + 2))
		{
			OLED_SetPos(x, y);
			for (j = 0; j < 16; j++)
				WriteDat(CN16[i].Msk[j]);
			OLED_SetPos(x, y + 1);
			for (j = 16; j < 32; j++)
				WriteDat(CN16[i].Msk[j]);
			return;
		}
	}
	if (i == num)
	{
		OLED_SetPos(x, y);
		for (j = 0; j < 16; j++)
			WriteDat(CN16[0].Msk[j]);
		OLED_SetPos(x, y + 1);
		for (j = 16; j < 32; j++)
			WriteDat(CN16[0].Msk[j]);
	}
}
/// @brief 显示中文
/// @param x 0-127
/// @param y 0-6(7)
/// @param s 汉字
void OLED_Showchinese(uint8_t x, uint8_t y, char *s)
{
	uint16_t num;
	num = sizeof(CNn) / sizeof(CN);
	int i, j;
	for (i = 0; i < num; i++)
	{
		if (CNn[i].Index[0] == *s && CNn[i].Index[1] == *(s + 1) && CNn[i].Index[2] == *(s + 2))
		{
			OLED_SetPos(x, y);
			for (j = 0; j < 16; j++)
				WriteDat(CNn[i].Msk[j]);
			OLED_SetPos(x, y + 1);
			for (j = 16; j < 32; j++)
				WriteDat(CNn[i].Msk[j]);
		}
	}
}
/// @brief 显示中文字符串
/// @param x 0-127
/// @param y 0-6(7)
/// @param size 16:16x16 36:36x36
/// @param s 中文字符串
void OLED_ShowchineseStr(uint8_t x, uint8_t y, uint8_t size, char *str)
{
	while (*str != '\0')
	{
		if (x > 127)
		{
			x = 0;
			y += 2;
		}
		if (size == 16)
		{
			OLED_Showchinese16(x, y, str);
		}
		else
			OLED_Showchinese(x, y, str);

		x += size;
		str += 3;
	}
}

/****************************************************************************/

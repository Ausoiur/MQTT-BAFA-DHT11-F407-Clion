#ifndef __BEEP_H
#define __BEEP_H

#include "stm32f4xx.h"
#define   L1     262-1//�͵� do ��Ƶ��
#define   L2     294-1//�͵� re ��Ƶ��
#define   L3     330-1//�͵� mi ��Ƶ��
#define   L4     350-1//�͵� fa ��Ƶ��
#define   L5     392-1//�͵� sol ��Ƶ��
#define   L6     440-1//�͵� la ��Ƶ��
#define   L7     494-1//�͵� si ��Ƶ��
                                               
#define   M1     524-1//�е� do ��Ƶ��
#define   M2     588-1//�е� re ��Ƶ��
#define   M3     660-1//�е� mi ��Ƶ��
#define   M4     700-1//�е� fa ��Ƶ��
#define   M5     784-1//�е� sol ��Ƶ��
#define   M6     880-1//�е� la ��Ƶ��
#define   M7     988-1//�е� si ��Ƶ��
 
#define   H1     1048-1//�ߵ� do ��Ƶ��
#define   H2     1176-1//�ߵ� re ��Ƶ��
#define   H3     1320-1//�ߵ� mi ��Ƶ��
#define   H4     1480-1//�ߵ� fa ��Ƶ��
#define   H5     1640-1//�ߵ� sol ��Ƶ��
#define   H6     1760-1//�ߵ� la ��Ƶ��
#define   H7     1976-1//�ߵ� si ��Ƶ��
 
#define   S      0//������

void Beep_Config(void);
void set_beep(uint16_t f);
extern volatile uint32_t beep_h;
extern volatile uint32_t beep_l;

#endif

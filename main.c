/**********************************************************************
*	@File       MAIN.C	 		
*	@Author		JOSIMAR PEREIRA LEITE
*	@Country	Brazil
*	@Date		18/10/2025
*
*	Copyright (C) 2024  JOSIMAR PEREIRA LEITE
*
*	This program is free software: you can redistribute it and/or modify
*	it under the terms of the GNU General Public License as published by
*	the Free Software Foundation, either version 3 of the License, or
*	(at your option) any later version.
*
************************************************************************/
#include "main.h"
#include "ks0066.h"
#include "utils.h"
#include "sdcard.h"

unsigned char f_jmp[3];
unsigned char f_oem[8];
unsigned short f_bytes_per_sector;
unsigned char f_sector_per_cluster;
unsigned short f_reserved_sector_count;
unsigned char f_number_of_fats;
unsigned short f_root_entry_count;
unsigned short f_total_of_sector;
unsigned char f_media;
unsigned short f_fat_size_16; // sector_per_fat
unsigned short f_sector_per_track;
unsigned short f_number_heads;
unsigned long f_hidden_sectors;
unsigned long f_total_sectors32;

int i;
const unsigned char * target = 0;
static unsigned char f_buf[512] = { 0 };
long first_root_sector = 0;
long root_directory_sectors = 0;
long root_entry_data = 0;

///////////////////////////////////////////////////////////////////////////////////
//
//
//
//
static void f_get_bpb(void)
{
    SDCARD_read_single_block(0, f_buf);
    
	f_jmp[0] = f_buf[0];
	f_jmp[1] = f_buf[1];
	f_jmp[2] = f_buf[2];
	f_oem[0] = f_buf[3];
	f_oem[1] = f_buf[4];
	f_oem[2] = f_buf[5];
	f_oem[3] = f_buf[6];
	f_oem[4] = f_buf[7];
	f_oem[5] = f_buf[8];
	f_oem[6] = f_buf[9];
	f_oem[7] = f_buf[10];
	f_bytes_per_sector = (unsigned short)((f_buf[12] << 8)|f_buf[11]);
	f_sector_per_cluster = (f_buf[13]);
	f_reserved_sector_count = (unsigned short)((f_buf[15]<<8)|f_buf[14]);
	f_number_of_fats = (f_buf[16]);
	f_root_entry_count = (unsigned short)((f_buf[18]<<8)|f_buf[17]);
	f_total_of_sector = (unsigned short)((f_buf[20]<<8)|f_buf[19]);
	f_media = (f_buf[21]);
	f_fat_size_16 = (unsigned short)((f_buf[23]<<8)|f_buf[22]); // sector_per_fat
	f_sector_per_track = (unsigned short)((f_buf[25]<<8)|f_buf[24]);
	f_number_heads = (unsigned short)((f_buf[27]<<8)|f_buf[26]);
	f_hidden_sectors = (unsigned long)((f_buf[31]<<24)|(f_buf[30]<<16)|(f_buf[29]<<8)|(f_buf[28]));
	f_total_sectors32 = ((unsigned long)((f_buf[35]<<24)|(f_buf[34]<<16)|(f_buf[33]<<8)|(f_buf[32])));
}

void main(void)
{
    Pic18f2520_init();     
    
    __delay_ms(250);
    
    KS0066_Init();
    
    SDCARD__init();
    
    f_get_bpb();

    int number_of_cluster = 3;
    
	first_root_sector = f_reserved_sector_count + f_number_of_fats * f_fat_size_16;
	root_directory_sectors = (f_root_entry_count * 32) / 32;		
    root_entry_data = (first_root_sector * root_directory_sectors);
    
    root_entry_data = ( root_entry_data + (number_of_cluster * 32));
            
    SDCARD_read_single_block((root_entry_data), f_buf);
    
    KS0066_Goto(0, 0);
    KS0066_Char( f_buf[0] );
    KS0066_Char( f_buf[1] );
    KS0066_Char( f_buf[2] );
    KS0066_Char( f_buf[3] );
    KS0066_Char( f_buf[4] );
    KS0066_Char( f_buf[5] );
    KS0066_Char( f_buf[6] );
    KS0066_Char( f_buf[7] );
    KS0066_Char( '.' );
    KS0066_Char( f_buf[8] );
    KS0066_Char( f_buf[9] );
    KS0066_Char( f_buf[10] );
    
    long root_dir = ((f_root_entry_count * 32) / f_bytes_per_sector);
	long FirstDataSector = (f_reserved_sector_count + (f_number_of_fats * f_fat_size_16)) + root_dir;

    FirstDataSector = (number_of_cluster * (f_bytes_per_sector * f_sector_per_cluster)) + (512 * FirstDataSector);
            
    __delay_ms(250);
    
    SDCARD_read_single_block((FirstDataSector), f_buf);
    
    KS0066_Goto(0, 1);    
    int i;
    for(i = 0; i < 16; i++) KS0066_Char( f_buf[i] );

    while(1)
    {      
        
    }
    
    return;
}

/*
 * flash_intf.h
 *
 * Created: 29/04/2018 01:12:04 م
 *  Author: reda.abdelhameid
 */ 


#ifndef FLASH_ADDRESS_H
#define FLASH_ADDRESS_H
/*
=========================================================================
 *         Include files
 * ===========================================================================================*/

#define FLASH_SECTOR_SIZE       (uint16_t)4096
#define NUM_PAGES_PER_SECTOR    (uint8_t)16
#define MAX_NUM_SECTORS         (uint16_t)1024
#define NUM_BYTES_PER_PAGE      (uint16_t)256
   
/************************************* general addressess *************************************/
#define Optical_Managment_guek_Key_ID_START_PAGE_INDEX           (uint8_t)0 
#define Optical_Managment_guek_Key_ID_END_PAGE_INDEX             (uint8_t)3 
#define Optical_Managment_guek_Key_ID_SECTOR                     297//sector  

#define ASSO_NAME_SECURITY0_ID_START_PAGE_INDEX                  (uint8_t)4
#define ASSO_NAME_SECURITY0_ID_END_PAGE_INDEX                    (uint8_t)4
#define ASSO_NAME_SECURITY0_ID_SECTOR                            297//sector

#define PW_MANAGER_CLIENT_OPTO_ID_START_PAGE_INDEX               (uint8_t)5
#define PW_MANAGER_CLIENT_OPTO_ID_END_PAGE_INDEX                 (uint8_t)5
#define PW_MANAGER_CLIENT_OPTO_ID_SECTOR                         297//sector

#define HDLC_PHYSICAL_ID_ID_BYTE_INDEX                           (uint8_t)0
#define HDLC_PHYSICAL_ID_ID_START_PAGE_INDEX                     6
#define HDLC_PHYSICAL_ID_ID_END_PAGE_INDEX                       6
#define HDLC_PHYSICAL_ID_ID_SECTOR                               297//sector
   
   
/******************************** flash_app defined addressess ***********************************/
#define ID_SECTOR_ADD 	   			                  0//sector
#define FLAG_SECTOR_ADD 	   			          499//sector
#define FLAG_APP_SECTOR_ADD 	   			          500//sector
#define COUNTER_SECTOR_ADD 	   			          430//sector

// PageAdress = SectorADD*16 + pageIndex
/*--- Image Data Sectors ---*/
#define PRV_IMAGE_SECTOR_START_ADD		                  431 //sector
#define PRV_IMAGE_SECTOR_END_ADD		                  498//sector

#define CURRENT_IMAGE_SECTOR_START_ADD		                  301 //sector
#define CURRENT_IMAGE_SECTOR_END_ADD		                  370//sector

#define NEW_IMAGE_SECTOR_START_ADD		                  371//sector
#define NEW_IMAGE_SECTOR_END_ADD		                  429//sector

#define BOOT_IMAGE_SECTOR_START_ADD     	                  528//sector
#define BOOT_IMAGE_SECTOR_END_ADD		                  534//sector

#define NEW_BOOT_IMAGE_SECTOR_START_ADD		                  535//sector
#define NEW_BOOT_IMAGE_SECTOR_END_ADD    	                  540//sector

/*--- Id of every record or image saved in the first of each page in this sector and make the remaining reserved  ---*/
#define MONEY_ID_PAGE_INDEX		   	                 (uint8_t)0
#define BILLING_ID_PAGE_INDEX		                         (uint8_t)1
#define CONFIG_METER_ID_PAGE_INDEX		                 (uint8_t)2
#define EVENT_RECORD_ID_PAGE_INDEX	                         (uint8_t)3
#define LOAD_PROFILE_ID_PAGE_INDEX	       	                 (uint8_t)4

/*--- Images Information ID ---*/
#define PRV_IMAGE_INFO_PAGE_INDEX        	                 (uint8_t)5
#define CURRENT_IMAGE_INFO_PAGE_INDEX     	                 (uint8_t)6
#define FUTURE_IMAGE_INFO_PAGE_INDEX	   	   	         (uint8_t)7
#define CURRENT_BOOTLOADER_INFO_PAGE_INDEX                       (uint8_t)8
#define NEW_BOOTLOADER_INFO_PAGE_INDEX	    	                 (uint8_t)9
#define FLAG_IMAGE_INDICATION_PAGE_INDEX  	                 (uint8_t)10

/*--- Records Data Sectors ---*/
#define ROFILE_SECTOR_NUMBERS			                  272
#define PROFILE_SECTOR_START_ADD                                  25//sector
#define PROFILE_SECTOR_END_ADD                                    296//sector

#define EVENT_RECORD_SECTOR_NUMBERS	                          8
#define EVENT_RECORD_SECTOR_START_ADD                             16//sector
#define EVENT_RECORD_SECTOR_END_ADD                               23//sector

#define CONFIG_RECORD_SECTOR_NUMBERS	 	                  5
#define CONFIG_RECORD_SECTOR_START_ADD                            10//sector
#define CONFIG_RECORD_SECTOR_END_ADD                              14//sector

#define BILLING_RECORD_SECTOR_NUMBERS		                  3
#define BILLING_RECORD_SECTOR_START_ADD                           6//sector
#define BILLING_RECORD_SECTOR_END_ADD                             8//sector
   
#define MONEY_RECORD_SECTOR_NUMBERS 		                  4
#define MONEY_RECORD_SECTOR_START_ADD                             1//sector
#define MONEY_RECORD_SECTOR_END_ADD                               4//sector

   
#endif	// end of file
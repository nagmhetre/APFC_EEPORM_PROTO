#ifndef EEPROM_24LC64_H
#define EEPROM_24LC64_H

#include "i2c_drv.h"

#define EEPROM_24LC64_SIZE_BYTES   8192U
#define EEPROM_24LC64_PAGE_SIZE    32U
#define EEPROM_24LC64_DEFAULT_ADDR 0x50U

#define EEPROM_PAGE_ADDR(page)  ((uint16_t)((page) * EEPROM_24LC64_PAGE_SIZE))

#define Page_0                  EEPROM_PAGE_ADDR(0)
#define Page_1                  EEPROM_PAGE_ADDR(1)
#define Page_2                  EEPROM_PAGE_ADDR(2)
#define Page_3                  EEPROM_PAGE_ADDR(3)
#define Page_4                  EEPROM_PAGE_ADDR(4)
#define Page_5                  EEPROM_PAGE_ADDR(5)
#define Page_6                  EEPROM_PAGE_ADDR(6)
#define Page_7                  EEPROM_PAGE_ADDR(7)
#define Page_8                  EEPROM_PAGE_ADDR(8)
#define Page_9                  EEPROM_PAGE_ADDR(9)

#define Page_10                  EEPROM_PAGE_ADDR(10)
#define Page_11                   EEPROM_PAGE_ADDR(11)
#define Page_12                  EEPROM_PAGE_ADDR(12)
#define Page_13                  EEPROM_PAGE_ADDR(13)
#define Page_14                  EEPROM_PAGE_ADDR(14)
#define Page_15                  EEPROM_PAGE_ADDR(15)
#define Page_16                  EEPROM_PAGE_ADDR(16)
#define Page_17                  EEPROM_PAGE_ADDR(17)
#define Page_18                  EEPROM_PAGE_ADDR(18)
#define Page_19                  EEPROM_PAGE_ADDR(19)

#define Page_20                  EEPROM_PAGE_ADDR(20)
#define Page_21                  EEPROM_PAGE_ADDR(21)
#define Page_22                  EEPROM_PAGE_ADDR(22)
#define Page_23                  EEPROM_PAGE_ADDR(23)
#define Page_24                  EEPROM_PAGE_ADDR(24)
#define Page_25                  EEPROM_PAGE_ADDR(25)
#define Page_26                  EEPROM_PAGE_ADDR(26)
#define Page_27                  EEPROM_PAGE_ADDR(27)
#define Page_28                  EEPROM_PAGE_ADDR(28)
#define Page_29                  EEPROM_PAGE_ADDR(29)

#define Page_30                  EEPROM_PAGE_ADDR(30)
#define Page_31                  EEPROM_PAGE_ADDR(31)
#define Page_32                  EEPROM_PAGE_ADDR(32)
#define Page_33                  EEPROM_PAGE_ADDR(33)
#define Page_34                  EEPROM_PAGE_ADDR(34)
#define Page_35                  EEPROM_PAGE_ADDR(35)
#define Page_36                  EEPROM_PAGE_ADDR(36)
#define Page_37                  EEPROM_PAGE_ADDR(37)
#define Page_38                  EEPROM_PAGE_ADDR(38)
#define Page_39                  EEPROM_PAGE_ADDR(39)

#define Page_40                  EEPROM_PAGE_ADDR(40)
#define Page_41                  EEPROM_PAGE_ADDR(41)
#define Page_42                  EEPROM_PAGE_ADDR(42)
#define Page_43                  EEPROM_PAGE_ADDR(43)
#define Page_44                  EEPROM_PAGE_ADDR(44)
#define Page_45                  EEPROM_PAGE_ADDR(45)
#define Page_46                  EEPROM_PAGE_ADDR(46)
#define Page_47                  EEPROM_PAGE_ADDR(47)
#define Page_48                  EEPROM_PAGE_ADDR(48)
#define Page_49                  EEPROM_PAGE_ADDR(49)

#define Page_50                  EEPROM_PAGE_ADDR(50)
#define Page_51                  EEPROM_PAGE_ADDR(51)
#define Page_52                  EEPROM_PAGE_ADDR(52)
#define Page_53                  EEPROM_PAGE_ADDR(53)
#define Page_54                  EEPROM_PAGE_ADDR(54)
#define Page_55                  EEPROM_PAGE_ADDR(55)
#define Page_56                  EEPROM_PAGE_ADDR(56)
#define Page_57                  EEPROM_PAGE_ADDR(57)
#define Page_58                  EEPROM_PAGE_ADDR(58)
#define Page_59                  EEPROM_PAGE_ADDR(59)

#define Page_60                  EEPROM_PAGE_ADDR(60)
#define Page_61                  EEPROM_PAGE_ADDR(61)
#define Page_62                  EEPROM_PAGE_ADDR(62)
#define Page_63                  EEPROM_PAGE_ADDR(63)
#define Page_64                  EEPROM_PAGE_ADDR(64)
#define Page_65                  EEPROM_PAGE_ADDR(65)
#define Page_66                  EEPROM_PAGE_ADDR(66)
#define Page_67                  EEPROM_PAGE_ADDR(67)
#define Page_68                  EEPROM_PAGE_ADDR(68)
#define Page_69                  EEPROM_PAGE_ADDR(69)

#define Page_70                  EEPROM_PAGE_ADDR(70)
#define Page_71                  EEPROM_PAGE_ADDR(71)
#define Page_72                  EEPROM_PAGE_ADDR(72)
#define Page_73                  EEPROM_PAGE_ADDR(73)
#define Page_74                  EEPROM_PAGE_ADDR(74)
#define Page_75                  EEPROM_PAGE_ADDR(75)
#define Page_76                  EEPROM_PAGE_ADDR(76)
#define Page_77                  EEPROM_PAGE_ADDR(77)
#define Page_78                  EEPROM_PAGE_ADDR(78)
#define Page_79                  EEPROM_PAGE_ADDR(79)

#define Page_80                  EEPROM_PAGE_ADDR(80)
#define Page_81                  EEPROM_PAGE_ADDR(81)
#define Page_82                  EEPROM_PAGE_ADDR(82)
#define Page_83                  EEPROM_PAGE_ADDR(83)
#define Page_84                  EEPROM_PAGE_ADDR(84)
#define Page_85                  EEPROM_PAGE_ADDR(85)
#define Page_86                  EEPROM_PAGE_ADDR(86)
#define Page_87                  EEPROM_PAGE_ADDR(87)
#define Page_88                  EEPROM_PAGE_ADDR(88)
#define Page_89                  EEPROM_PAGE_ADDR(89)

#define Page_90                  EEPROM_PAGE_ADDR(90)
#define Page_91                  EEPROM_PAGE_ADDR(91)
#define Page_92                  EEPROM_PAGE_ADDR(92)
#define Page_93                  EEPROM_PAGE_ADDR(93)
#define Page_94                  EEPROM_PAGE_ADDR(94)
#define Page_95                  EEPROM_PAGE_ADDR(95)
#define Page_96                  EEPROM_PAGE_ADDR(96)
#define Page_97                  EEPROM_PAGE_ADDR(97)
#define Page_98                  EEPROM_PAGE_ADDR(98)
#define Page_99                  EEPROM_PAGE_ADDR(99)

#define Page_100                  EEPROM_PAGE_ADDR(100)
#define Page_101                  EEPROM_PAGE_ADDR(101)
#define Page_102                  EEPROM_PAGE_ADDR(102)
#define Page_103                  EEPROM_PAGE_ADDR(103)
#define Page_104                  EEPROM_PAGE_ADDR(104)
#define Page_105                  EEPROM_PAGE_ADDR(105)
#define Page_106                  EEPROM_PAGE_ADDR(106)
#define Page_107                  EEPROM_PAGE_ADDR(107)
#define Page_108                  EEPROM_PAGE_ADDR(108)
#define Page_109                  EEPROM_PAGE_ADDR(109)

#define Page_110                  EEPROM_PAGE_ADDR(110)
#define Page_111                  EEPROM_PAGE_ADDR(111)
#define Page_112                  EEPROM_PAGE_ADDR(112)
#define Page_113                  EEPROM_PAGE_ADDR(113)
#define Page_114                  EEPROM_PAGE_ADDR(114)
#define Page_115                  EEPROM_PAGE_ADDR(115)
#define Page_116                  EEPROM_PAGE_ADDR(116)
#define Page_117                  EEPROM_PAGE_ADDR(117)
#define Page_118                  EEPROM_PAGE_ADDR(118)
#define Page_119                  EEPROM_PAGE_ADDR(119)

#define Page_120                  EEPROM_PAGE_ADDR(120)
#define Page_121                  EEPROM_PAGE_ADDR(121)
#define Page_122                  EEPROM_PAGE_ADDR(122)
#define Page_123                  EEPROM_PAGE_ADDR(123)
#define Page_124                  EEPROM_PAGE_ADDR(124)
#define Page_125                  EEPROM_PAGE_ADDR(125)
#define Page_126                  EEPROM_PAGE_ADDR(126)
#define Page_127                  EEPROM_PAGE_ADDR(127)
#define Page_128                  EEPROM_PAGE_ADDR(128)
#define Page_129                  EEPROM_PAGE_ADDR(129)

#define Page_130                  EEPROM_PAGE_ADDR(130)
#define Page_131                  EEPROM_PAGE_ADDR(131)
#define Page_132                  EEPROM_PAGE_ADDR(132)
#define Page_133                  EEPROM_PAGE_ADDR(133)
#define Page_134                  EEPROM_PAGE_ADDR(134)
#define Page_135                  EEPROM_PAGE_ADDR(135)
#define Page_136                  EEPROM_PAGE_ADDR(136)
#define Page_137                  EEPROM_PAGE_ADDR(137)
#define Page_138                  EEPROM_PAGE_ADDR(138)
#define Page_139                  EEPROM_PAGE_ADDR(139)

#define Page_140                  EEPROM_PAGE_ADDR(140)
#define Page_141                  EEPROM_PAGE_ADDR(141)
#define Page_142                  EEPROM_PAGE_ADDR(142)
#define Page_143                  EEPROM_PAGE_ADDR(143)
#define Page_144                  EEPROM_PAGE_ADDR(144)
#define Page_145                  EEPROM_PAGE_ADDR(145)
#define Page_146                  EEPROM_PAGE_ADDR(146)
#define Page_147                  EEPROM_PAGE_ADDR(147)
#define Page_148                  EEPROM_PAGE_ADDR(148)
#define Page_149                  EEPROM_PAGE_ADDR(149)

#define Page_150                  EEPROM_PAGE_ADDR(150)
#define Page_151                  EEPROM_PAGE_ADDR(151)
#define Page_152                  EEPROM_PAGE_ADDR(152)
#define Page_153                  EEPROM_PAGE_ADDR(153)
#define Page_154                  EEPROM_PAGE_ADDR(154)
#define Page_155                  EEPROM_PAGE_ADDR(155)
#define Page_156                  EEPROM_PAGE_ADDR(156)
#define Page_157                  EEPROM_PAGE_ADDR(157)
#define Page_158                  EEPROM_PAGE_ADDR(158)
#define Page_159                  EEPROM_PAGE_ADDR(159)

#define Page_160                  EEPROM_PAGE_ADDR(160)
#define Page_161                  EEPROM_PAGE_ADDR(161)
#define Page_162                  EEPROM_PAGE_ADDR(162)
#define Page_163                  EEPROM_PAGE_ADDR(163)
#define Page_164                  EEPROM_PAGE_ADDR(164)
#define Page_165                  EEPROM_PAGE_ADDR(165)
#define Page_166                  EEPROM_PAGE_ADDR(166)
#define Page_167                  EEPROM_PAGE_ADDR(167)
#define Page_168                  EEPROM_PAGE_ADDR(168)
#define Page_169                  EEPROM_PAGE_ADDR(169)

#define Page_170                  EEPROM_PAGE_ADDR(170)
#define Page_171                  EEPROM_PAGE_ADDR(171)
#define Page_172                  EEPROM_PAGE_ADDR(172)
#define Page_173                  EEPROM_PAGE_ADDR(173)
#define Page_174                  EEPROM_PAGE_ADDR(174)
#define Page_175                  EEPROM_PAGE_ADDR(175)
#define Page_176                  EEPROM_PAGE_ADDR(176)
#define Page_177                  EEPROM_PAGE_ADDR(177)
#define Page_178                  EEPROM_PAGE_ADDR(178)
#define Page_179                  EEPROM_PAGE_ADDR(179)

#define Page_180                  EEPROM_PAGE_ADDR(180)
#define Page_181                  EEPROM_PAGE_ADDR(181)
#define Page_182                  EEPROM_PAGE_ADDR(182)
#define Page_183                  EEPROM_PAGE_ADDR(183)
#define Page_184                  EEPROM_PAGE_ADDR(184)
#define Page_185                  EEPROM_PAGE_ADDR(185)
#define Page_186                  EEPROM_PAGE_ADDR(186)
#define Page_187                  EEPROM_PAGE_ADDR(187)
#define Page_188                  EEPROM_PAGE_ADDR(188)
#define Page_189                  EEPROM_PAGE_ADDR(189)

#define Page_190                  EEPROM_PAGE_ADDR(190)
#define Page_191                  EEPROM_PAGE_ADDR(191)
#define Page_192                  EEPROM_PAGE_ADDR(192)
#define Page_193                  EEPROM_PAGE_ADDR(193)
#define Page_194                  EEPROM_PAGE_ADDR(194)
#define Page_195                  EEPROM_PAGE_ADDR(195)
#define Page_196                  EEPROM_PAGE_ADDR(196)
#define Page_197                  EEPROM_PAGE_ADDR(197)
#define Page_198                  EEPROM_PAGE_ADDR(198)
#define Page_199                  EEPROM_PAGE_ADDR(199)

#define Page_200                  EEPROM_PAGE_ADDR(200)
#define Page_201                  EEPROM_PAGE_ADDR(201)
#define Page_202                  EEPROM_PAGE_ADDR(202)
#define Page_203                  EEPROM_PAGE_ADDR(203)
#define Page_204                  EEPROM_PAGE_ADDR(204)
#define Page_205                  EEPROM_PAGE_ADDR(205)
#define Page_206                  EEPROM_PAGE_ADDR(206)
#define Page_207                  EEPROM_PAGE_ADDR(207)
#define Page_208                  EEPROM_PAGE_ADDR(208)
#define Page_209                  EEPROM_PAGE_ADDR(209)

#define Page_210                  EEPROM_PAGE_ADDR(210)
#define Page_211                  EEPROM_PAGE_ADDR(211)
#define Page_212                  EEPROM_PAGE_ADDR(212)
#define Page_213                  EEPROM_PAGE_ADDR(213)
#define Page_214                  EEPROM_PAGE_ADDR(214)
#define Page_215                  EEPROM_PAGE_ADDR(215)
#define Page_216                  EEPROM_PAGE_ADDR(216)
#define Page_217                  EEPROM_PAGE_ADDR(217)
#define Page_218                  EEPROM_PAGE_ADDR(218)
#define Page_219                  EEPROM_PAGE_ADDR(219)

#define Page_220                  EEPROM_PAGE_ADDR(220)
#define Page_221                  EEPROM_PAGE_ADDR(221)
#define Page_222                  EEPROM_PAGE_ADDR(222)
#define Page_223                  EEPROM_PAGE_ADDR(223)
#define Page_224                  EEPROM_PAGE_ADDR(224)
#define Page_225                  EEPROM_PAGE_ADDR(225)
#define Page_226                  EEPROM_PAGE_ADDR(226)
#define Page_227                  EEPROM_PAGE_ADDR(227)
#define Page_228                  EEPROM_PAGE_ADDR(228)
#define Page_229                  EEPROM_PAGE_ADDR(229)

#define Page_230                  EEPROM_PAGE_ADDR(230)
#define Page_231                  EEPROM_PAGE_ADDR(231)
#define Page_232                  EEPROM_PAGE_ADDR(232)
#define Page_233                  EEPROM_PAGE_ADDR(233)
#define Page_234                  EEPROM_PAGE_ADDR(234)
#define Page_235                  EEPROM_PAGE_ADDR(235)
#define Page_236                  EEPROM_PAGE_ADDR(236)
#define Page_237                  EEPROM_PAGE_ADDR(237)
#define Page_238                  EEPROM_PAGE_ADDR(238)
#define Page_239                  EEPROM_PAGE_ADDR(239)

#define Page_240                  EEPROM_PAGE_ADDR(240)
#define Page_241                  EEPROM_PAGE_ADDR(241)
#define Page_242                  EEPROM_PAGE_ADDR(242)
#define Page_243                  EEPROM_PAGE_ADDR(243)
#define Page_244                  EEPROM_PAGE_ADDR(244)
#define Page_245                  EEPROM_PAGE_ADDR(245)
#define Page_246                  EEPROM_PAGE_ADDR(246)
#define Page_247                  EEPROM_PAGE_ADDR(247)
#define Page_248                  EEPROM_PAGE_ADDR(248)
#define Page_249                  EEPROM_PAGE_ADDR(249)

#define Page_250                  EEPROM_PAGE_ADDR(250)
#define Page_251                  EEPROM_PAGE_ADDR(251)
#define Page_252                  EEPROM_PAGE_ADDR(252)
#define Page_253                  EEPROM_PAGE_ADDR(253)
#define Page_254                  EEPROM_PAGE_ADDR(254)
#define Page_255                EEPROM_PAGE_ADDR(255)  // 0x1FE0

#define EEPROM_POWER_GPIO       4U
#define EEPROM_WP_GPIO          8U
#define EEPROM_POWER_ON_LEVEL   1U
#define EEPROM_WP_PROTECT_LEVEL 1U

typedef enum{
    EEPROM_OK = 0,
    EEPROM_ERROR_ARGUMENT,
    EEPROM_ERROR_RANGE,
    EEPROM_ERROR_I2C,
    EEPROM_ERROR_TIMEOUT,
    EEPROM_ERROR_VERIFY
} EEPROM_Status;

void EEPROM_Port_init(void);
void EEPROM_Port_powerOn(void);
void EEPROM_Port_powerOff(void);
void EEPROM_Port_setWriteProtect(bool protect);
void EEPROM_Port_delayMs(uint16_t ms);

EEPROM_Status EEPROM24_Init(uint16_t slaveAddress);
EEPROM_Status EEPROM24_Read(uint16_t address, uint8_t *data, uint8_t length);
EEPROM_Status EEPROM24_Write(uint16_t address, const uint8_t *data, uint8_t length);
EEPROM_Status EEPROM24_WritePage(uint16_t address, const uint8_t *data, uint8_t length);
EEPROM_Status EEPROM24_ReadPage(uint16_t pageNumber, uint8_t data[32]);
EEPROM_Status EEPROM24_WritePageNumber(uint16_t pageNumber, const uint8_t data[32]);
EEPROM_Status EEPROM24_Probe(void);

#endif

//--------------------------------------------------------------------------------------------------------------------------------------------------------------
/*[-] END OF FILE [-]*/


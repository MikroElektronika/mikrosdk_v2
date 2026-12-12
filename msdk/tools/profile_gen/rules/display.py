"""Values of the display stack that depend on the board or the MCU card.

Ports of the board and card name tests in
  components/tft7/lib/CMakeLists.txt     bus of the board's EasyTFT connector
  components/tft8/lib/CMakeLists.txt     bus of the TFT board connector
  middleware/tp_mikroe/lib/CMakeLists.txt and set_tp_mikroe_pins() in
  cmake/utils.cmake                      wiring of the resistive touch panel
  CMakeLists.txt                         MCU cards without EasyTFT pins
check_displays.py proves them against CMake.
"""

from .base import matches

# tft8, by MCU card, in CMake's order: (cards, cards with the other bus, bus, the other bus).
CARD_BUS = (
    (r'(^MCU_CARD_(.+)_STM32$)',
     r'(^MCU_CARD_FOR_STM32$)|(^MCU_CARD_((4)|(([1][123457])|([2][02345678])|([3][12])))_FOR_STM32$)', 8, 16),
    (r'(^MCU_CARD_(.+)_PIC$)', r'(^MCU_CARD_(([247])|([1][01]))_FOR_PIC$)', 16, 8),
    (r'(^MCU_CARD_(.+)_PIC32$)', r'(^MCU_CARD_FOR_PIC32$)|(^MCU_CARD_3_FOR_PIC32$)', 16, 8),
    (r'(^MCU_CARD_(.+)_KINETIS$)', r'(^MCU_CARD_5_FOR_KINETIS$)', 16, 8),
    (r'(^MCU_CARD_(.+)TIVA$)', None, 16, None),
    (r'(^MCU_CARD_(.+)RISC_V$)', None, 8, None),
    (r'(^SIBRAIN_FOR_ATMEGA$)', None, 16, None),
    (r'(^SIBRAIN_FOR_([D].PIC|PIC[2])(.+)$)', None, 8, None),
)


def card_bus(card):
    """MSDK_MCU_CARD_TFT_BUS: 16 unless CMake says otherwise."""
    for cards, others, bus, other_bus in CARD_BUS:
        if matches(card, cards):
            return other_bus if others and matches(card, others) else bus
    return 16


def card_without_tft(card):
    """MSDK_MCU_CARD_NO_TFT"""
    return int(card == 'EASYMX_PRO_V7_FOR_TIVA_MCU_CARD_WITH_TM4C123GH6PMI')


def board_tft7_bus(board):
    """MSDK_BOARD_TFT7_BUS"""
    return 8 if matches(board, r'(^BOARD_EASY((MX(.+)_V7.+$)|(PIC_V[78]$)|(PIC_.+V7$)|(AVR_V[78])))'
                               r'|(^MIKROMEDIAFOR.+$)') else 16


def board_tft8_bus(board):
    """MSDK_BOARD_TFT8_BUS: 0 = the MCU card decides."""
    if matches(board, '^MIKROMEDIA3(.+)$'):
        return 8
    if matches(board, '^MIKROMEDIA[45](.+)$'):
        return 8 if matches(board, '^(.+)PIC32MZ(.+)$') else 16
    if matches(board, '^MIKROMEDIA(PLUS|7FOR)(.+)$'):
        return 8 if matches(board, '^(.+)PIC32MX(.+)$') else 16
    return 0


def board_tp_wiring(board):
    """MSDK_BOARD_TP_WIRING"""
    if board == 'BOARD_EASYPIC_FUSION_V7':
        return 2
    return 1 if matches(board, '^MIKROMEDIAFORPIC18F[JK]$') else 0

/* Compiled in both builds by check_targets.py: what an Ethernet application includes. */
#include "hw_eth.h"
#include "eth_driver.h"
#include "drivers/phy/lan8720_driver.h"

const NicDriver *eth_user_mac = &ETHERNET_DRIVER_HANDLER;
const PhyDriver *eth_user_phy = ETHERNET_PHY_CHIP;

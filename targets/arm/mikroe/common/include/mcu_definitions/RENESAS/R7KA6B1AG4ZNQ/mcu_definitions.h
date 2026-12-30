/****************************************************************************
**
** Copyright (C) ${COPYRIGHT_YEAR} MikroElektronika d.o.o.
** Contact: https://www.mikroe.com/contact
**
** This file is part of the mikroSDK package
**
** Commercial License Usage
**
** Licensees holding valid commercial NECTO compilers AI licenses may use this
** file in accordance with the commercial license agreement provided with the
** Software or, alternatively, in accordance with the terms contained in
** a written agreement between you and The MikroElektronika Company.
** For licensing terms and conditions see
** https://www.mikroe.com/legal/software-license-agreement.
** For further information use the contact form at
** https://www.mikroe.com/contact.
**
**
** GNU Lesser General Public License Usage
**
** Alternatively, this file may be used for
** non-commercial projects under the terms of the GNU Lesser
** General Public License version 3 as published by the Free Software
** Foundation: https://www.gnu.org/licenses/lgpl-3.0.html.
**
** The above copyright notice and this permission notice shall be
** included in all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
** EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
** OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
** IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
** DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT
** OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE
** OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
**
****************************************************************************/
/*!
 * @file  mcu_definitions.h
 * @brief MCU specific pin and module definitions.
 */

#ifndef MCU_DEFINITIONS_H_
#define MCU_DEFINITIONS_H_

#include "mcu_reg_addresses.h"

//GPIO
#define __P000_CN
#define __P001_CN
#define __P002_CN
#define __P003_CN
#define __P004_CN
#define __P005_CN
#define __P006_CN
#define __P007_CN
#define __P008_CN
#define __P009_CN
#define __P010_CN
#define __P011_CN
#define __P012_CN
#define __P013_CN
#define __P014_CN
#define __P015_CN
#define __P016_CN
#define __P017_CN
#define __P018_CN
#define __P019_CN
#define __P020_CN
#define __P021_CN
#define __P022_CN
#define __P023_CN
#define __P100_CN
#define __P101_CN
#define __P102_CN
#define __P103_CN
#define __P104_CN
#define __P105_CN
#define __P106_CN
#define __P107_CN

#define __PORT_0_CN
#define __PORT_1_CN

#define PORT_SIZE (32)
#define PORT_COUNT (2)
//EOF GPIO

//ADC
#ifdef __P007_CN
#define ADC0_P007_AN006
#endif
#ifdef __P008_CN
#define ADC0_P008_AN007
#endif
#ifdef __P009_CN
#define ADC0_P009_AN005
#endif
#ifdef __P018_CN
#define ADC0_P018_AN004
#endif
#ifdef __P019_CN
#define ADC0_P019_AN003
#endif
#ifdef __P020_CN
#define ADC0_P020_AN002
#endif
#ifdef __P021_CN
#define ADC0_P021_AN001
#endif
#ifdef __P022_CN
#define ADC0_P022_AN000
#endif

#define ADC_MODULE_0 1

#define ADC_MODULE_COUNT 1
//EOF ADC

//I2C
#ifdef __P000_CN
#define I2C1_SCL_P000_AF34
#define I2C1_SDA_P000_AF35
#define I2C2_SCL_P000_AF36
#define I2C2_SDA_P000_AF37
#define I2C3_SCL_P000_AF38
#define I2C3_SDA_P000_AF39
#endif
#ifdef __P001_CN
#define I2C1_SCL_P001_AF34
#define I2C1_SDA_P001_AF35
#define I2C2_SCL_P001_AF36
#define I2C2_SDA_P001_AF37
#define I2C3_SCL_P001_AF38
#define I2C3_SDA_P001_AF39
#endif
#ifdef __P002_CN
#define I2C1_SCL_P002_AF34
#define I2C1_SDA_P002_AF35
#define I2C2_SCL_P002_AF36
#define I2C2_SDA_P002_AF37
#define I2C3_SCL_P002_AF38
#define I2C3_SDA_P002_AF39
#endif
#ifdef __P003_CN
#define I2C1_SCL_P003_AF34
#define I2C1_SDA_P003_AF35
#define I2C2_SCL_P003_AF36
#define I2C2_SDA_P003_AF37
#define I2C3_SCL_P003_AF38
#define I2C3_SDA_P003_AF39
#endif
#ifdef __P004_CN
#define I2C1_SCL_P004_AF34
#define I2C1_SDA_P004_AF35
#define I2C2_SCL_P004_AF36
#define I2C2_SDA_P004_AF37
#define I2C3_SCL_P004_AF38
#define I2C3_SDA_P004_AF39
#endif
#ifdef __P005_CN
#define I2C1_SCL_P005_AF34
#define I2C1_SDA_P005_AF35
#define I2C2_SCL_P005_AF36
#define I2C2_SDA_P005_AF37
#define I2C3_SCL_P005_AF38
#define I2C3_SDA_P005_AF39
#endif
#ifdef __P006_CN
#define I2C1_SCL_P006_AF34
#define I2C1_SDA_P006_AF35
#define I2C2_SCL_P006_AF36
#define I2C2_SDA_P006_AF37
#define I2C3_SCL_P006_AF38
#define I2C3_SDA_P006_AF39
#endif
#ifdef __P007_CN
#define I2C1_SCL_P007_AF34
#define I2C1_SDA_P007_AF35
#define I2C2_SCL_P007_AF36
#define I2C2_SDA_P007_AF37
#define I2C3_SCL_P007_AF38
#define I2C3_SDA_P007_AF39
#endif
#ifdef __P008_CN
#define I2C1_SCL_P008_AF34
#define I2C1_SDA_P008_AF35
#define I2C2_SCL_P008_AF36
#define I2C2_SDA_P008_AF37
#define I2C3_SCL_P008_AF38
#define I2C3_SDA_P008_AF39
#endif
#ifdef __P009_CN
#define I2C1_SCL_P009_AF34
#define I2C1_SDA_P009_AF35
#define I2C2_SCL_P009_AF36
#define I2C2_SDA_P009_AF37
#define I2C3_SCL_P009_AF38
#define I2C3_SDA_P009_AF39
#endif
#ifdef __P010_CN
#define I2C1_SCL_P010_AF34
#define I2C1_SDA_P010_AF35
#define I2C2_SCL_P010_AF36
#define I2C2_SDA_P010_AF37
#define I2C3_SCL_P010_AF38
#define I2C3_SDA_P010_AF39
#endif
#ifdef __P011_CN
#define I2C1_SCL_P011_AF34
#define I2C1_SDA_P011_AF35
#define I2C2_SCL_P011_AF36
#define I2C2_SDA_P011_AF37
#define I2C3_SCL_P011_AF38
#define I2C3_SDA_P011_AF39
#endif
#ifdef __P012_CN
#define I2C1_SCL_P012_AF34
#define I2C1_SDA_P012_AF35
#define I2C2_SCL_P012_AF36
#define I2C2_SDA_P012_AF37
#define I2C3_SCL_P012_AF38
#define I2C3_SDA_P012_AF39
#endif
#ifdef __P013_CN
#define I2C1_SCL_P013_AF34
#define I2C1_SDA_P013_AF35
#define I2C2_SCL_P013_AF36
#define I2C2_SDA_P013_AF37
#define I2C3_SCL_P013_AF38
#define I2C3_SDA_P013_AF39
#endif
#ifdef __P014_CN
#define I2C1_SCL_P014_AF34
#define I2C1_SDA_P014_AF35
#define I2C2_SCL_P014_AF36
#define I2C2_SDA_P014_AF37
#define I2C3_SCL_P014_AF38
#define I2C3_SDA_P014_AF39
#endif
#ifdef __P015_CN
#define I2C1_SCL_P015_AF34
#define I2C1_SDA_P015_AF35
#define I2C2_SCL_P015_AF36
#define I2C2_SDA_P015_AF37
#define I2C3_SCL_P015_AF38
#define I2C3_SDA_P015_AF39
#endif
#ifdef __P016_CN
#define I2C1_SCL_P016_AF34
#define I2C1_SDA_P016_AF35
#define I2C2_SCL_P016_AF36
#define I2C2_SDA_P016_AF37
#define I2C3_SCL_P016_AF38
#define I2C3_SDA_P016_AF39
#endif
#ifdef __P017_CN
#define I2C1_SCL_P017_AF34
#define I2C1_SDA_P017_AF35
#define I2C2_SCL_P017_AF36
#define I2C2_SDA_P017_AF37
#define I2C3_SCL_P017_AF38
#define I2C3_SDA_P017_AF39
#endif
#ifdef __P018_CN
#define I2C1_SCL_P018_AF34
#define I2C1_SDA_P018_AF35
#define I2C2_SCL_P018_AF36
#define I2C2_SDA_P018_AF37
#define I2C3_SCL_P018_AF38
#define I2C3_SDA_P018_AF39
#endif
#ifdef __P019_CN
#define I2C1_SCL_P019_AF34
#define I2C1_SDA_P019_AF35
#define I2C2_SCL_P019_AF36
#define I2C2_SDA_P019_AF37
#define I2C3_SCL_P019_AF38
#define I2C3_SDA_P019_AF39
#endif
#ifdef __P020_CN
#define I2C1_SCL_P020_AF34
#define I2C1_SDA_P020_AF35
#define I2C2_SCL_P020_AF36
#define I2C2_SDA_P020_AF37
#define I2C3_SCL_P020_AF38
#define I2C3_SDA_P020_AF39
#endif
#ifdef __P021_CN
#define I2C1_SCL_P021_AF34
#define I2C1_SDA_P021_AF35
#define I2C2_SCL_P021_AF36
#define I2C2_SDA_P021_AF37
#define I2C3_SCL_P021_AF38
#define I2C3_SDA_P021_AF39
#endif
#ifdef __P022_CN
#define I2C1_SCL_P022_AF34
#define I2C1_SDA_P022_AF35
#define I2C2_SCL_P022_AF36
#define I2C2_SDA_P022_AF37
#define I2C3_SCL_P022_AF38
#define I2C3_SDA_P022_AF39
#endif
#ifdef __P023_CN
#define I2C1_SCL_P023_AF34
#define I2C1_SDA_P023_AF35
#define I2C2_SCL_P023_AF36
#define I2C2_SDA_P023_AF37
#define I2C3_SCL_P023_AF38
#define I2C3_SDA_P023_AF39
#endif
#ifdef __P100_CN
#define I2C1_SCL_P100_AF34
#define I2C1_SDA_P100_AF35
#define I2C2_SCL_P100_AF36
#define I2C2_SDA_P100_AF37
#define I2C3_SCL_P100_AF38
#define I2C3_SDA_P100_AF39
#endif
#ifdef __P101_CN
#define I2C1_SCL_P101_AF34
#define I2C1_SDA_P101_AF35
#define I2C2_SCL_P101_AF36
#define I2C2_SDA_P101_AF37
#define I2C3_SCL_P101_AF38
#define I2C3_SDA_P101_AF39
#endif
#ifdef __P102_CN
#define I2C1_SCL_P102_AF34
#define I2C1_SDA_P102_AF35
#define I2C2_SCL_P102_AF36
#define I2C2_SDA_P102_AF37
#define I2C3_SCL_P102_AF38
#define I2C3_SDA_P102_AF39
#endif
#ifdef __P103_CN
#define I2C1_SCL_P103_AF34
#define I2C1_SDA_P103_AF35
#define I2C2_SCL_P103_AF36
#define I2C2_SDA_P103_AF37
#define I2C3_SCL_P103_AF38
#define I2C3_SDA_P103_AF39
#endif
#ifdef __P104_CN
#define I2C1_SCL_P104_AF34
#define I2C1_SDA_P104_AF35
#define I2C2_SCL_P104_AF36
#define I2C2_SDA_P104_AF37
#define I2C3_SCL_P104_AF38
#define I2C3_SDA_P104_AF39
#endif
#ifdef __P105_CN
#define I2C1_SCL_P105_AF34
#define I2C1_SDA_P105_AF35
#define I2C2_SCL_P105_AF36
#define I2C2_SDA_P105_AF37
#define I2C3_SCL_P105_AF38
#define I2C3_SDA_P105_AF39
#endif
#ifdef __P106_CN
#define I2C1_SCL_P106_AF34
#define I2C1_SDA_P106_AF35
#define I2C2_SCL_P106_AF36
#define I2C2_SDA_P106_AF37
#define I2C3_SCL_P106_AF38
#define I2C3_SDA_P106_AF39
#endif
#ifdef __P107_CN
#define I2C1_SCL_P107_AF34
#define I2C1_SDA_P107_AF35
#define I2C2_SCL_P107_AF36
#define I2C2_SDA_P107_AF37
#define I2C3_SCL_P107_AF38
#define I2C3_SDA_P107_AF39
#endif

#define I2C_MODULE_1 1
#define I2C_MODULE_2 2
#define I2C_MODULE_3 3

#define I2C_MODULE_COUNT 3
//EOF I2C

//SPI
#ifdef __P000_CN
#define SPI1_SCK_P000_AF21
#define SPI1_MISO_P000_AF19
#define SPI1_MOSI_P000_AF20
#define SPI2_SCK_P000_AF26
#define SPI2_MISO_P000_AF24
#define SPI2_MOSI_P000_AF25
#define SPI3_SCK_P000_AF31
#define SPI3_MISO_P000_AF29
#define SPI3_MOSI_P000_AF30
#endif
#ifdef __P001_CN
#define SPI1_SCK_P001_AF21
#define SPI1_MISO_P001_AF19
#define SPI1_MOSI_P001_AF20
#define SPI2_SCK_P001_AF26
#define SPI2_MISO_P001_AF24
#define SPI2_MOSI_P001_AF25
#define SPI3_SCK_P001_AF31
#define SPI3_MISO_P001_AF29
#define SPI3_MOSI_P001_AF30
#endif
#ifdef __P002_CN
#define SPI1_SCK_P002_AF21
#define SPI1_MISO_P002_AF19
#define SPI1_MOSI_P002_AF20
#define SPI2_SCK_P002_AF26
#define SPI2_MISO_P002_AF24
#define SPI2_MOSI_P002_AF25
#define SPI3_SCK_P002_AF31
#define SPI3_MISO_P002_AF29
#define SPI3_MOSI_P002_AF30
#endif
#ifdef __P003_CN
#define SPI1_SCK_P003_AF21
#define SPI1_MISO_P003_AF19
#define SPI1_MOSI_P003_AF20
#define SPI2_SCK_P003_AF26
#define SPI2_MISO_P003_AF24
#define SPI2_MOSI_P003_AF25
#define SPI3_SCK_P003_AF31
#define SPI3_MISO_P003_AF29
#define SPI3_MOSI_P003_AF30
#endif
#ifdef __P004_CN
#define SPI1_SCK_P004_AF21
#define SPI1_MISO_P004_AF19
#define SPI1_MOSI_P004_AF20
#define SPI2_SCK_P004_AF26
#define SPI2_MISO_P004_AF24
#define SPI2_MOSI_P004_AF25
#define SPI3_SCK_P004_AF31
#define SPI3_MISO_P004_AF29
#define SPI3_MOSI_P004_AF30
#endif
#ifdef __P005_CN
#define SPI1_SCK_P005_AF21
#define SPI1_MISO_P005_AF19
#define SPI1_MOSI_P005_AF20
#define SPI2_SCK_P005_AF26
#define SPI2_MISO_P005_AF24
#define SPI2_MOSI_P005_AF25
#define SPI3_SCK_P005_AF31
#define SPI3_MISO_P005_AF29
#define SPI3_MOSI_P005_AF30
#endif
#ifdef __P006_CN
#define SPI1_SCK_P006_AF21
#define SPI1_MISO_P006_AF19
#define SPI1_MOSI_P006_AF20
#define SPI2_SCK_P006_AF26
#define SPI2_MISO_P006_AF24
#define SPI2_MOSI_P006_AF25
#define SPI3_SCK_P006_AF31
#define SPI3_MISO_P006_AF29
#define SPI3_MOSI_P006_AF30
#endif
#ifdef __P007_CN
#define SPI1_SCK_P007_AF21
#define SPI1_MISO_P007_AF19
#define SPI1_MOSI_P007_AF20
#define SPI2_SCK_P007_AF26
#define SPI2_MISO_P007_AF24
#define SPI2_MOSI_P007_AF25
#define SPI3_SCK_P007_AF31
#define SPI3_MISO_P007_AF29
#define SPI3_MOSI_P007_AF30
#endif
#ifdef __P008_CN
#define SPI1_SCK_P008_AF21
#define SPI1_MISO_P008_AF19
#define SPI1_MOSI_P008_AF20
#define SPI2_SCK_P008_AF26
#define SPI2_MISO_P008_AF24
#define SPI2_MOSI_P008_AF25
#define SPI3_SCK_P008_AF31
#define SPI3_MISO_P008_AF29
#define SPI3_MOSI_P008_AF30
#endif
#ifdef __P009_CN
#define SPI1_SCK_P009_AF21
#define SPI1_MISO_P009_AF19
#define SPI1_MOSI_P009_AF20
#define SPI2_SCK_P009_AF26
#define SPI2_MISO_P009_AF24
#define SPI2_MOSI_P009_AF25
#define SPI3_SCK_P009_AF31
#define SPI3_MISO_P009_AF29
#define SPI3_MOSI_P009_AF30
#endif
#ifdef __P010_CN
#define SPI1_SCK_P010_AF21
#define SPI1_MISO_P010_AF19
#define SPI1_MOSI_P010_AF20
#define SPI2_SCK_P010_AF26
#define SPI2_MISO_P010_AF24
#define SPI2_MOSI_P010_AF25
#define SPI3_SCK_P010_AF31
#define SPI3_MISO_P010_AF29
#define SPI3_MOSI_P010_AF30
#endif
#ifdef __P011_CN
#define SPI1_SCK_P011_AF21
#define SPI1_MISO_P011_AF19
#define SPI1_MOSI_P011_AF20
#define SPI2_SCK_P011_AF26
#define SPI2_MISO_P011_AF24
#define SPI2_MOSI_P011_AF25
#define SPI3_SCK_P011_AF31
#define SPI3_MISO_P011_AF29
#define SPI3_MOSI_P011_AF30
#endif
#ifdef __P012_CN
#define SPI1_SCK_P012_AF21
#define SPI1_MISO_P012_AF19
#define SPI1_MOSI_P012_AF20
#define SPI2_SCK_P012_AF26
#define SPI2_MISO_P012_AF24
#define SPI2_MOSI_P012_AF25
#define SPI3_SCK_P012_AF31
#define SPI3_MISO_P012_AF29
#define SPI3_MOSI_P012_AF30
#endif
#ifdef __P013_CN
#define SPI1_SCK_P013_AF21
#define SPI1_MISO_P013_AF19
#define SPI1_MOSI_P013_AF20
#define SPI2_SCK_P013_AF26
#define SPI2_MISO_P013_AF24
#define SPI2_MOSI_P013_AF25
#define SPI3_SCK_P013_AF31
#define SPI3_MISO_P013_AF29
#define SPI3_MOSI_P013_AF30
#endif
#ifdef __P014_CN
#define SPI1_SCK_P014_AF21
#define SPI1_MISO_P014_AF19
#define SPI1_MOSI_P014_AF20
#define SPI2_SCK_P014_AF26
#define SPI2_MISO_P014_AF24
#define SPI2_MOSI_P014_AF25
#define SPI3_SCK_P014_AF31
#define SPI3_MISO_P014_AF29
#define SPI3_MOSI_P014_AF30
#endif
#ifdef __P015_CN
#define SPI1_SCK_P015_AF21
#define SPI1_MISO_P015_AF19
#define SPI1_MOSI_P015_AF20
#define SPI2_SCK_P015_AF26
#define SPI2_MISO_P015_AF24
#define SPI2_MOSI_P015_AF25
#define SPI3_SCK_P015_AF31
#define SPI3_MISO_P015_AF29
#define SPI3_MOSI_P015_AF30
#endif
#ifdef __P016_CN
#define SPI1_SCK_P016_AF21
#define SPI1_MISO_P016_AF19
#define SPI1_MOSI_P016_AF20
#define SPI2_SCK_P016_AF26
#define SPI2_MISO_P016_AF24
#define SPI2_MOSI_P016_AF25
#define SPI3_SCK_P016_AF31
#define SPI3_MISO_P016_AF29
#define SPI3_MOSI_P016_AF30
#endif
#ifdef __P017_CN
#define SPI1_SCK_P017_AF21
#define SPI1_MISO_P017_AF19
#define SPI1_MOSI_P017_AF20
#define SPI2_SCK_P017_AF26
#define SPI2_MISO_P017_AF24
#define SPI2_MOSI_P017_AF25
#define SPI3_SCK_P017_AF31
#define SPI3_MISO_P017_AF29
#define SPI3_MOSI_P017_AF30
#endif
#ifdef __P018_CN
#define SPI1_SCK_P018_AF21
#define SPI1_MISO_P018_AF19
#define SPI1_MOSI_P018_AF20
#define SPI2_SCK_P018_AF26
#define SPI2_MISO_P018_AF24
#define SPI2_MOSI_P018_AF25
#define SPI3_SCK_P018_AF31
#define SPI3_MISO_P018_AF29
#define SPI3_MOSI_P018_AF30
#endif
#ifdef __P019_CN
#define SPI1_SCK_P019_AF21
#define SPI1_MISO_P019_AF19
#define SPI1_MOSI_P019_AF20
#define SPI2_SCK_P019_AF26
#define SPI2_MISO_P019_AF24
#define SPI2_MOSI_P019_AF25
#define SPI3_SCK_P019_AF31
#define SPI3_MISO_P019_AF29
#define SPI3_MOSI_P019_AF30
#endif
#ifdef __P020_CN
#define SPI1_SCK_P020_AF21
#define SPI1_MISO_P020_AF19
#define SPI1_MOSI_P020_AF20
#define SPI2_SCK_P020_AF26
#define SPI2_MISO_P020_AF24
#define SPI2_MOSI_P020_AF25
#define SPI3_SCK_P020_AF31
#define SPI3_MISO_P020_AF29
#define SPI3_MOSI_P020_AF30
#endif
#ifdef __P021_CN
#define SPI1_SCK_P021_AF21
#define SPI1_MISO_P021_AF19
#define SPI1_MOSI_P021_AF20
#define SPI2_SCK_P021_AF26
#define SPI2_MISO_P021_AF24
#define SPI2_MOSI_P021_AF25
#define SPI3_SCK_P021_AF31
#define SPI3_MISO_P021_AF29
#define SPI3_MOSI_P021_AF30
#endif
#ifdef __P022_CN
#define SPI1_SCK_P022_AF21
#define SPI1_MISO_P022_AF19
#define SPI1_MOSI_P022_AF20
#define SPI2_SCK_P022_AF26
#define SPI2_MISO_P022_AF24
#define SPI2_MOSI_P022_AF25
#define SPI3_SCK_P022_AF31
#define SPI3_MISO_P022_AF29
#define SPI3_MOSI_P022_AF30
#endif
#ifdef __P023_CN
#define SPI1_SCK_P023_AF21
#define SPI1_MISO_P023_AF19
#define SPI1_MOSI_P023_AF20
#define SPI2_SCK_P023_AF26
#define SPI2_MISO_P023_AF24
#define SPI2_MOSI_P023_AF25
#define SPI3_SCK_P023_AF31
#define SPI3_MISO_P023_AF29
#define SPI3_MOSI_P023_AF30
#endif
#ifdef __P100_CN
#define SPI1_SCK_P100_AF21
#define SPI1_MISO_P100_AF19
#define SPI1_MOSI_P100_AF20
#define SPI2_SCK_P100_AF26
#define SPI2_MISO_P100_AF24
#define SPI2_MOSI_P100_AF25
#define SPI3_SCK_P100_AF31
#define SPI3_MISO_P100_AF29
#define SPI3_MOSI_P100_AF30
#endif
#ifdef __P101_CN
#define SPI1_SCK_P101_AF21
#define SPI1_MISO_P101_AF19
#define SPI1_MOSI_P101_AF20
#define SPI2_SCK_P101_AF26
#define SPI2_MISO_P101_AF24
#define SPI2_MOSI_P101_AF25
#define SPI3_SCK_P101_AF31
#define SPI3_MISO_P101_AF29
#define SPI3_MOSI_P101_AF30
#endif
#ifdef __P102_CN
#define SPI1_SCK_P102_AF21
#define SPI1_MISO_P102_AF19
#define SPI1_MOSI_P102_AF20
#define SPI2_SCK_P102_AF26
#define SPI2_MISO_P102_AF24
#define SPI2_MOSI_P102_AF25
#define SPI3_SCK_P102_AF31
#define SPI3_MISO_P102_AF29
#define SPI3_MOSI_P102_AF30
#endif
#ifdef __P103_CN
#define SPI1_SCK_P103_AF21
#define SPI1_MISO_P103_AF19
#define SPI1_MOSI_P103_AF20
#define SPI2_SCK_P103_AF26
#define SPI2_MISO_P103_AF24
#define SPI2_MOSI_P103_AF25
#define SPI3_SCK_P103_AF31
#define SPI3_MISO_P103_AF29
#define SPI3_MOSI_P103_AF30
#endif
#ifdef __P104_CN
#define SPI1_SCK_P104_AF21
#define SPI1_MISO_P104_AF19
#define SPI1_MOSI_P104_AF20
#define SPI2_SCK_P104_AF26
#define SPI2_MISO_P104_AF24
#define SPI2_MOSI_P104_AF25
#define SPI3_SCK_P104_AF31
#define SPI3_MISO_P104_AF29
#define SPI3_MOSI_P104_AF30
#endif
#ifdef __P105_CN
#define SPI1_SCK_P105_AF21
#define SPI1_MISO_P105_AF19
#define SPI1_MOSI_P105_AF20
#define SPI2_SCK_P105_AF26
#define SPI2_MISO_P105_AF24
#define SPI2_MOSI_P105_AF25
#define SPI3_SCK_P105_AF31
#define SPI3_MISO_P105_AF29
#define SPI3_MOSI_P105_AF30
#endif
#ifdef __P106_CN
#define SPI1_SCK_P106_AF21
#define SPI1_MISO_P106_AF19
#define SPI1_MOSI_P106_AF20
#define SPI2_SCK_P106_AF26
#define SPI2_MISO_P106_AF24
#define SPI2_MOSI_P106_AF25
#define SPI3_SCK_P106_AF31
#define SPI3_MISO_P106_AF29
#define SPI3_MOSI_P106_AF30
#endif
#ifdef __P107_CN
#define SPI1_SCK_P107_AF21
#define SPI1_MISO_P107_AF19
#define SPI1_MOSI_P107_AF20
#define SPI2_SCK_P107_AF26
#define SPI2_MISO_P107_AF24
#define SPI2_MOSI_P107_AF25
#define SPI3_SCK_P107_AF31
#define SPI3_MISO_P107_AF29
#define SPI3_MOSI_P107_AF30
#endif

#define SPI_MODULE_1 1
#define SPI_MODULE_2 2
#define SPI_MODULE_3 3

#define SPI_MODULE_COUNT 3
//EOF SPI

//TIM
#ifdef __P000_CN
#define TIM8_P000_AF55
#endif
#ifdef __P009_CN
#define TIM7_P009_AF55
#endif
#ifdef __P017_CN
#define TIM2_P017_AF55
#endif
#ifdef __P018_CN
#define TIM1_P018_AF55
#endif
#ifdef __P019_CN
#define TIM3_P019_AF55
#endif
#ifdef __P020_CN
#define TIM4_P020_AF55
#endif
#ifdef __P021_CN
#define TIM5_P021_AF55
#endif
#ifdef __P022_CN
#define TIM6_P022_AF55
#endif

#define TIM_MODULE_1 1
#define TIM_MODULE_2 2
#define TIM_MODULE_3 3
#define TIM_MODULE_4 4
#define TIM_MODULE_5 5
#define TIM_MODULE_6 6
#define TIM_MODULE_7 7
#define TIM_MODULE_8 8

#define TIM_MODULE_COUNT 8
//EOF TIM

//UART
#ifdef __P000_CN
#define UART1_TX_P000_AF2
#define UART1_RX_P000_AF1
#define UART2_TX_P000_AF4
#define UART2_RX_P000_AF3
#define UART3_TX_P000_AF10
#define UART3_RX_P000_AF9
#define UART4_TX_P000_AF14
#define UART4_RX_P000_AF13
#endif
#ifdef __P001_CN
#define UART1_TX_P001_AF2
#define UART1_RX_P001_AF1
#define UART2_TX_P001_AF4
#define UART2_RX_P001_AF3
#define UART3_TX_P001_AF10
#define UART3_RX_P001_AF9
#define UART4_TX_P001_AF14
#define UART4_RX_P001_AF13
#endif
#ifdef __P002_CN
#define UART1_TX_P002_AF2
#define UART1_RX_P002_AF1
#define UART2_TX_P002_AF4
#define UART2_RX_P002_AF3
#define UART3_TX_P002_AF10
#define UART3_RX_P002_AF9
#define UART4_TX_P002_AF14
#define UART4_RX_P002_AF13
#endif
#ifdef __P003_CN
#define UART1_TX_P003_AF2
#define UART1_RX_P003_AF1
#define UART2_TX_P003_AF4
#define UART2_RX_P003_AF3
#define UART3_TX_P003_AF10
#define UART3_RX_P003_AF9
#define UART4_TX_P003_AF14
#define UART4_RX_P003_AF13
#endif
#ifdef __P004_CN
#define UART1_TX_P004_AF2
#define UART1_RX_P004_AF1
#define UART2_TX_P004_AF4
#define UART2_RX_P004_AF3
#define UART3_TX_P004_AF10
#define UART3_RX_P004_AF9
#define UART4_TX_P004_AF14
#define UART4_RX_P004_AF13
#endif
#ifdef __P005_CN
#define UART1_TX_P005_AF2
#define UART1_RX_P005_AF1
#define UART2_TX_P005_AF4
#define UART2_RX_P005_AF3
#define UART3_TX_P005_AF10
#define UART3_RX_P005_AF9
#define UART4_TX_P005_AF14
#define UART4_RX_P005_AF13
#endif
#ifdef __P006_CN
#define UART1_TX_P006_AF2
#define UART1_RX_P006_AF1
#define UART2_TX_P006_AF4
#define UART2_RX_P006_AF3
#define UART3_TX_P006_AF10
#define UART3_RX_P006_AF9
#define UART4_TX_P006_AF14
#define UART4_RX_P006_AF13
#endif
#ifdef __P007_CN
#define UART1_TX_P007_AF2
#define UART1_RX_P007_AF1
#define UART2_TX_P007_AF4
#define UART2_RX_P007_AF3
#define UART3_TX_P007_AF10
#define UART3_RX_P007_AF9
#define UART4_TX_P007_AF14
#define UART4_RX_P007_AF13
#endif
#ifdef __P008_CN
#define UART1_TX_P008_AF2
#define UART1_RX_P008_AF1
#define UART2_TX_P008_AF4
#define UART2_RX_P008_AF3
#define UART3_TX_P008_AF10
#define UART3_RX_P008_AF9
#define UART4_TX_P008_AF14
#define UART4_RX_P008_AF13
#endif
#ifdef __P009_CN
#define UART1_TX_P009_AF2
#define UART1_RX_P009_AF1
#define UART2_TX_P009_AF4
#define UART2_RX_P009_AF3
#define UART3_TX_P009_AF10
#define UART3_RX_P009_AF9
#define UART4_TX_P009_AF14
#define UART4_RX_P009_AF13
#endif
#ifdef __P010_CN
#define UART1_TX_P010_AF2
#define UART1_RX_P010_AF1
#define UART2_TX_P010_AF4
#define UART2_RX_P010_AF3
#define UART3_TX_P010_AF10
#define UART3_RX_P010_AF9
#define UART4_TX_P010_AF14
#define UART4_RX_P010_AF13
#endif
#ifdef __P011_CN
#define UART1_TX_P011_AF2
#define UART1_RX_P011_AF1
#define UART2_TX_P011_AF4
#define UART2_RX_P011_AF3
#define UART3_TX_P011_AF10
#define UART3_RX_P011_AF9
#define UART4_TX_P011_AF14
#define UART4_RX_P011_AF13
#endif
#ifdef __P012_CN
#define UART1_TX_P012_AF2
#define UART1_RX_P012_AF1
#define UART2_TX_P012_AF4
#define UART2_RX_P012_AF3
#define UART3_TX_P012_AF10
#define UART3_RX_P012_AF9
#define UART4_TX_P012_AF14
#define UART4_RX_P012_AF13
#endif
#ifdef __P013_CN
#define UART1_TX_P013_AF2
#define UART1_RX_P013_AF1
#define UART2_TX_P013_AF4
#define UART2_RX_P013_AF3
#define UART3_TX_P013_AF10
#define UART3_RX_P013_AF9
#define UART4_TX_P013_AF14
#define UART4_RX_P013_AF13
#endif
#ifdef __P014_CN
#define UART1_TX_P014_AF2
#define UART1_RX_P014_AF1
#define UART2_TX_P014_AF4
#define UART2_RX_P014_AF3
#define UART3_TX_P014_AF10
#define UART3_RX_P014_AF9
#define UART4_TX_P014_AF14
#define UART4_RX_P014_AF13
#endif
#ifdef __P015_CN
#define UART1_TX_P015_AF2
#define UART1_RX_P015_AF1
#define UART2_TX_P015_AF4
#define UART2_RX_P015_AF3
#define UART3_TX_P015_AF10
#define UART3_RX_P015_AF9
#define UART4_TX_P015_AF14
#define UART4_RX_P015_AF13
#endif
#ifdef __P016_CN
#define UART1_TX_P016_AF2
#define UART1_RX_P016_AF1
#define UART2_TX_P016_AF4
#define UART2_RX_P016_AF3
#define UART3_TX_P016_AF10
#define UART3_RX_P016_AF9
#define UART4_TX_P016_AF14
#define UART4_RX_P016_AF13
#endif
#ifdef __P017_CN
#define UART1_TX_P017_AF2
#define UART1_RX_P017_AF1
#define UART2_TX_P017_AF4
#define UART2_RX_P017_AF3
#define UART3_TX_P017_AF10
#define UART3_RX_P017_AF9
#define UART4_TX_P017_AF14
#define UART4_RX_P017_AF13
#endif
#ifdef __P018_CN
#define UART1_TX_P018_AF2
#define UART1_RX_P018_AF1
#define UART2_TX_P018_AF4
#define UART2_RX_P018_AF3
#define UART3_TX_P018_AF10
#define UART3_RX_P018_AF9
#define UART4_TX_P018_AF14
#define UART4_RX_P018_AF13
#endif
#ifdef __P019_CN
#define UART1_TX_P019_AF2
#define UART1_RX_P019_AF1
#define UART2_TX_P019_AF4
#define UART2_RX_P019_AF3
#define UART3_TX_P019_AF10
#define UART3_RX_P019_AF9
#define UART4_TX_P019_AF14
#define UART4_RX_P019_AF13
#endif
#ifdef __P020_CN
#define UART1_TX_P020_AF2
#define UART1_RX_P020_AF1
#define UART2_TX_P020_AF4
#define UART2_RX_P020_AF3
#define UART3_TX_P020_AF10
#define UART3_RX_P020_AF9
#define UART4_TX_P020_AF14
#define UART4_RX_P020_AF13
#endif
#ifdef __P021_CN
#define UART1_TX_P021_AF2
#define UART1_RX_P021_AF1
#define UART2_TX_P021_AF4
#define UART2_RX_P021_AF3
#define UART3_TX_P021_AF10
#define UART3_RX_P021_AF9
#define UART4_TX_P021_AF14
#define UART4_RX_P021_AF13
#endif
#ifdef __P022_CN
#define UART1_TX_P022_AF2
#define UART1_RX_P022_AF1
#define UART2_TX_P022_AF4
#define UART2_RX_P022_AF3
#define UART3_TX_P022_AF10
#define UART3_RX_P022_AF9
#define UART4_TX_P022_AF14
#define UART4_RX_P022_AF13
#endif
#ifdef __P023_CN
#define UART1_TX_P023_AF2
#define UART1_RX_P023_AF1
#define UART2_TX_P023_AF4
#define UART2_RX_P023_AF3
#define UART3_TX_P023_AF10
#define UART3_RX_P023_AF9
#define UART4_TX_P023_AF14
#define UART4_RX_P023_AF13
#endif
#ifdef __P100_CN
#define UART1_TX_P100_AF2
#define UART1_RX_P100_AF1
#define UART2_TX_P100_AF4
#define UART2_RX_P100_AF3
#define UART3_TX_P100_AF10
#define UART3_RX_P100_AF9
#define UART4_TX_P100_AF14
#define UART4_RX_P100_AF13
#endif
#ifdef __P101_CN
#define UART1_TX_P101_AF2
#define UART1_RX_P101_AF1
#define UART2_TX_P101_AF4
#define UART2_RX_P101_AF3
#define UART3_TX_P101_AF10
#define UART3_RX_P101_AF9
#define UART4_TX_P101_AF14
#define UART4_RX_P101_AF13
#endif
#ifdef __P102_CN
#define UART1_TX_P102_AF2
#define UART1_RX_P102_AF1
#define UART2_TX_P102_AF4
#define UART2_RX_P102_AF3
#define UART3_TX_P102_AF10
#define UART3_RX_P102_AF9
#define UART4_TX_P102_AF14
#define UART4_RX_P102_AF13
#endif
#ifdef __P103_CN
#define UART1_TX_P103_AF2
#define UART1_RX_P103_AF1
#define UART2_TX_P103_AF4
#define UART2_RX_P103_AF3
#define UART3_TX_P103_AF10
#define UART3_RX_P103_AF9
#define UART4_TX_P103_AF14
#define UART4_RX_P103_AF13
#endif
#ifdef __P104_CN
#define UART1_TX_P104_AF2
#define UART1_RX_P104_AF1
#define UART2_TX_P104_AF4
#define UART2_RX_P104_AF3
#define UART3_TX_P104_AF10
#define UART3_RX_P104_AF9
#define UART4_TX_P104_AF14
#define UART4_RX_P104_AF13
#endif
#ifdef __P105_CN
#define UART1_TX_P105_AF2
#define UART1_RX_P105_AF1
#define UART2_TX_P105_AF4
#define UART2_RX_P105_AF3
#define UART3_TX_P105_AF10
#define UART3_RX_P105_AF9
#define UART4_TX_P105_AF14
#define UART4_RX_P105_AF13
#endif
#ifdef __P106_CN
#define UART1_TX_P106_AF2
#define UART1_RX_P106_AF1
#define UART2_TX_P106_AF4
#define UART2_RX_P106_AF3
#define UART3_TX_P106_AF10
#define UART3_RX_P106_AF9
#define UART4_TX_P106_AF14
#define UART4_RX_P106_AF13
#endif
#ifdef __P107_CN
#define UART1_TX_P107_AF2
#define UART1_RX_P107_AF1
#define UART2_TX_P107_AF4
#define UART2_RX_P107_AF3
#define UART3_TX_P107_AF10
#define UART3_RX_P107_AF9
#define UART4_TX_P107_AF14
#define UART4_RX_P107_AF13
#endif

#define UART_MODULE_1 1
#define UART_MODULE_2 2
#define UART_MODULE_3 3
#define UART_MODULE_4 4

#define UART_MODULE_COUNT 4
//EOF UART

//IVT_TABLE
#define UART1_EVENT 0x0A6
#define UART1_NVIC 0
#define UART2_EVENT 0x0AA
#define UART2_NVIC 1
#define UART3_EVENT 0x0AE
#define UART3_NVIC 2
#define UART4_EVENT 0x0B2
#define UART4_NVIC 3
//EOF IVT_TABLE

#endif // MCU_DEFINITIONS_H_
// ------------------------------------------------------------------------- END

// SPDX-License-Identifier: GPL-2.0
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct ov8856 { int reset_gpio, xvclk; struct { int consumer; } supplies[3]; };
static char trace[64];
static int n, fault;
static void step(char c) { trace[n++]=c; trace[n]=0; }
static void gpiod_set_value_cansleep(int gpio,int value){step(value?'R':'r');}
static void usleep_range(int lo,int hi){step('0'+lo/1000);}
static int regulator_enable(int i){step("IAD"[i]);return fault==i?-5:0;}
static void regulator_disable(int i){step("iad"[i]);}
static int clk_prepare_enable(int i){step('C');return fault==3?-5:0;}
static void clk_disable_unprepare(int i){step('c');}
#include "power.inc"
int main(void) {
 struct ov8856 s={.supplies={{0},{1},{2}}};
 const char *want[]={"R2AIa","R2A","R2AIDia","R2AID2r2CR1dia","R2AID2r2C1c1R1dia"};
 for(fault=0;fault<5;fault++){
  n=0;
  int ret=citrus_power_up(&s);
  assert(ret==(fault==4?0:-5));
  if(!ret)citrus_power_down(&s);
  assert(!strcmp(trace,want[fault]));
  printf("PASS %d %s\n",fault,trace);
 }
}

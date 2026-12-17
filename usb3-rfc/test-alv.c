#include <stdbool.h>
#include <stdint.h>
#include <assert.h>
typedef uint32_t u32;
#define EPROBE_DEFER 517
#define PHY_TYPE_USB3 3
struct instance { int type; int efuse_sw_en; };
static int property, cell_rc, reads;
static u32 value;
static bool device_property_read_bool(int dev, const char *name) { (void)dev; (void)name; return property; }
static int nvmem_cell_read_variable_le_u32(int dev, const char *name, u32 *out) { (void)dev; (void)name; ++reads; if (!cell_rc) *out=value; return cell_rc; }
#define dev_dbg(...) ((void)0)
static int test(struct instance *instance) {
  int dev=0, ret=0;

	/* A valid USB3 efuse leaves hardware auto-load in control. */
	if (instance->type == PHY_TYPE_USB3 &&
	    device_property_read_bool(dev, "auto_load_valid")) {
		u32 valid;

		ret = nvmem_cell_read_variable_le_u32(dev, "auto_load_valid",
						      &valid);
		if (ret == -EPROBE_DEFER)
			return ret;
		if (!ret && valid == 1) {
			instance->efuse_sw_en = 0;
			dev_dbg(dev, "preserving USB3 hardware efuse auto-load\n");
			return 0;
		}
		if (ret)
			dev_dbg(dev, "USB3 auto-load validity unavailable: %d\n", ret);
	}

  return 99;
}
static void expect(int type, int prop, int readrc, u32 alv, int want, int sw, int count) {
  struct instance i={ type, 1 }; property=prop; cell_rc=readrc; value=alv; reads=0;
  assert(test(&i)==want && i.efuse_sw_en==sw && reads==count);
}
int main(void) {
  expect(3,1,0,1,0,0,1);
  expect(3,1,0,0,99,1,1);
  expect(3,1,0,2,99,1,1);
  expect(3,1,-5,1,99,1,1);
  expect(3,1,-EPROBE_DEFER,1,-EPROBE_DEFER,1,1);
  expect(3,0,0,1,99,1,0);
  expect(2,1,0,1,99,1,0);
  expect(4,1,0,1,99,1,0);
}

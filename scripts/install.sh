DIR="$(cd "$(dirname "$0")" && pwd -P)"
ROOT_DIR=$(realpath $DIR/..)
BUILD_DIR=$ROOT_DIR/build

# We expect a path to drift-os's resources/zero-externals/ 
# dir as first param
INSTALL_ROOT=$1

echo "Installing from"
echo $ROOT_DIR
echo "to"
echo $INSTALL_ROOT

# Copy everything from scripts dir to 
cp $BUILD_DIR/zero-m7_v0_0_1_debug.bin $INSTALL_ROOT/zero-m7_v0_0_1_debug.bin
cp $BUILD_DIR/zero-m7_v0_0_1_debug.elf $INSTALL_ROOT/zero-m7_v0_0_1_debug.elf
cp $BUILD_DIR/zero-m7_v0_0_1_release.bin $INSTALL_ROOT/zero-m7_v0_0_1_release.bin
cp $BUILD_DIR/zero-m7_v0_0_1_release.elf $INSTALL_ROOT/zero-m7_v0_0_1_release.elf
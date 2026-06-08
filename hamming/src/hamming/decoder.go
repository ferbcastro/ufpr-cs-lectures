package hamming

import (
	"fmt"
	"strconv"
)

const (
	BLOCK_SIZE = 8  // bytes
	WRITE_SIZE = 32 // bytes
)

func Decode(fileName string) {
	data, output := openFiles(fileName, ".hamming", ".dec")
	defer closeFiles(data, output)

	var h uint32
	for h = 0; data[h] != 10; h++ {
	}

	sizeStr := string(data[:h])
	size, err := strconv.ParseUint(sizeStr, 16, 32)
	if err != nil {
		fmt.Printf("deu ruim aqui")
	}

	var blockCount uint32
	var blockIdx uint32
	var writeBuffer uint32
	var writeBufferIdx byte // which pos to insert next
	var hammingBlock uint32
	for {
		blockIdx = h + 1 + blockCount*(BLOCK_SIZE+1)
		if blockIdx+BLOCK_SIZE >= uint32(len(data)) {
			if size != 0 {
				writeUint32ToFile(output, writeBuffer, byte(size))
			}
			break
		}

		hexStr := string(data[blockIdx : blockIdx+BLOCK_SIZE])
		blockCount++

		tmp, err := strconv.ParseUint(hexStr, 16, 32)
		if err != nil {
			fmt.Printf("deu ruim\n")
		}
		hammingBlock = uint32(tmp)

		hammingBlock = checkError(hammingBlock)
		hammingBlock = removeParityBits(hammingBlock)

		var j byte = 0
		for ; j < TOTAL_DATA_BITS; j++ {
			if isBitActive32(hammingBlock, j) {
				writeBuffer = setBit(writeBuffer, writeBufferIdx)
			}
			writeBufferIdx++

			if writeBufferIdx >= WRITE_SIZE {
				writeUint32ToFile(output, writeBuffer, 4)
				writeBuffer = 0
				writeBufferIdx = 0
				size -= 4
			}
		}
		hammingBlock = 0
	}
}

func checkError(blk uint32) uint32 {
	var xor, i uint32
	for i = 0; i < 31; i++ {
		if isBitActive32(blk, byte(i)) {
			xor ^= (i + 1)
		}
	}

	if xor != 0 {
		fmt.Printf("houve erro no bit %d\n", xor)
		return flipBit(blk, byte(xor)-1)
	}

	return blk
}

func removeParityBits(blk uint32) uint32 {
	var num uint32
	var i, j byte
	for i = 0; i < 32; i++ {
		if isPow2(i + 1) {
			continue
		}

		if isBitActive32(blk, i) {
			num = setBit(num, j)
		}

		j++
	}

	return num
}

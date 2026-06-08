package hamming

import (
	"fmt"
	"log"
)

var (
	TOTAL_HAMMING_BITS byte = 31
	TOTAL_DATA_BITS    byte = 26
	TOTAL_XOR_BITS     byte = TOTAL_HAMMING_BITS - TOTAL_DATA_BITS
	BLOCKS_PER_LINE    byte = 10
)

func Encode(fileName string) {
	data, output := openFiles(fileName, ".txt", ".hamming")
	defer closeFiles(data, output)

	fmt.Fprintf(output, "%x\n", len(data))

	var byteIdx int = 0
	var bitInByteIdx byte = 0
	var hammingBlock uint32
	var hammingBlockIdx byte
	var currentXor byte
	var lastPow2 byte
	var blocksCount byte = 0
	var eofReached bool = false
	for {
		hammingBlock = 0
		hammingBlockIdx = 3 /* first non 2 power position */
		currentXor = 0
		lastPow2 = 4
		for i := byte(0); i < TOTAL_DATA_BITS; i++ {
			if hammingBlockIdx == lastPow2 {
				lastPow2 = lastPow2 << 1
				hammingBlockIdx++
			}

			if isBitActive(data[byteIdx], bitInByteIdx) {
				currentXor = currentXor ^ hammingBlockIdx
				hammingBlock = setBit(hammingBlock, hammingBlockIdx-1)
			}
			hammingBlockIdx++
			bitInByteIdx++

			if bitInByteIdx == 8 {
				bitInByteIdx = 0
				byteIdx++
				if byteIdx == len(data) {
					fmt.Println("[", len(data), "]", "reached.")
					eofReached = true
					break
				}
			}
		}
		log.Printf("DEBUG: before xor [%032b]\n", hammingBlock)

		/* go backwards setting xor bits in hammingBlock */
		/*
			lastPow2 = 1 << (TOTAL_XOR_BITS - 1)
			for i := byte(0); i < TOTAL_XOR_BITS; i++ {
				if isBitActive(currentXor, i) {
					hammingBlock = setBit(hammingBlock, lastPow2-1)
				}
				lastPow2 = lastPow2 >> 1
			}
		*/

		for i := byte(0); i < TOTAL_XOR_BITS; i++ {
			if isBitActive(currentXor, i) {
				hammingBlock = setBit(hammingBlock, (1<<i)-1)
			}
		}

		log.Printf("DEBUG: after xor  [%032b]\n", hammingBlock)
		log.Printf("DEBUG: after xor  [%08x]\n", hammingBlock)

		fmt.Fprintf(output, "%08x", hammingBlock)
		blocksCount++
		if blocksCount == BLOCKS_PER_LINE {
			fmt.Fprintf(output, "\n")
			blocksCount = 0
		} else if !eofReached {
			fmt.Fprintf(output, " ")
		}

		if eofReached {
			fmt.Println("End of file reached. End of execution.")
			fmt.Fprintf(output, "\n")
			return
		}
	}

}

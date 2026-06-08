package hamming

import (
	"encoding/binary"
	"log"
	"os"
	"syscall"
)

func writeUint32ToFile(file *os.File, num uint32, c byte) {
	buf := make([]byte, 4)
	binary.LittleEndian.PutUint32(buf, num)
	file.Write(buf[:c])
}

func setBit(num uint32, bitIdx byte) uint32 {
	num = num | (1 << bitIdx)
	return num
}

func isBitActive(num byte, bitIdx byte) bool {
	return (1 & (num >> bitIdx)) == 1
}

func isBitActive32(num uint32, bitIdx byte) bool {
	return (1 & (num >> bitIdx)) == 1
}

func flipBit(num uint32, bitIdx byte) uint32 {
	if isBitActive32(num, bitIdx) {
		num = num &^ (1 << bitIdx)
	} else {
		num = num | (1 << bitIdx)
	}

	return num
}

// i need this cant cast bool to byte
func getBit(num uint32, bitIdx byte) byte {
	return byte(1 & (num >> bitIdx))
}

func isPow2(n byte) bool {
	return (n&(n-1) == 0)
}

func openFiles(fileName string, inputExtension, outputExtension string) ([]byte, *os.File) {
	input, err := os.Open(fileName + inputExtension)
	if err != nil {
		log.Println("Not able to open", "[", fileName, "]", "Exiting.")
		os.Exit(1)
	}
	defer input.Close()

	fileInfo, _ := input.Stat()
	data, err := syscall.Mmap(int(input.Fd()), 0, int(fileInfo.Size()),
		syscall.PROT_READ, syscall.MAP_SHARED)
	if err != nil {
		println("Not able to execute mmap", "[", fileName, "]", "Exiting.")
		os.Exit(1)
	}

	outputFileName := fileName + outputExtension
	output, err := os.Create(outputFileName)
	if err != nil {
		log.Println("Not able to create output file", "[", outputFileName, "]", "Exiting.")
		os.Exit(1)
	}

	return data, output
}

func closeFiles(data []byte, output *os.File) {
	syscall.Munmap(data)
}

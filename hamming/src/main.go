package main

import (
	"log"
	"os"
	"src/hamming"
)

func main() {
	args := os.Args[1:]
	if len(args) < 2 {
		log.Println("Expected <-d/-e> <file_name>. Exiting.")
		os.Exit(1)
	}
	fileName := args[1]
	switch args[0] {
	case "-d":
		hamming.Decode(fileName)
	case "-e":
		hamming.Encode(fileName)
	default:
		log.Println("Expected <-d/-e> <file_name>. Exiting.")
		os.Exit(1)
	}
}

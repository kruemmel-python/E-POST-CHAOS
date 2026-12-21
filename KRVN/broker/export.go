//go:build krvnshared && cgo

package main

/*
#include <stdint.h>
*/
import "C"
import (
	"flag"
	"os"
	"unsafe"
)

//export krvn_broker_v1
func krvn_broker_v1(argc C.int32_t, argv **C.char) C.int32_t {
	if argc < 1 || argc > 64 || argv == nil {
		return 2
	}
	args := make([]string, 0, int(argc))
	for _, a := range unsafe.Slice(argv, int(argc)) {
		if a == nil {
			return 2
		}
		args = append(args, C.GoString(a))
	}
	os.Args = args
	flag.CommandLine = flag.NewFlagSet("krvn", flag.ExitOnError)
	if e := run(); e != nil {
		return 1
	}
	return 0
}

package main

import ("fmt"; "os"; "os/exec")

func main() {
	out, err := exec.Command("spot32", append([]string{"request"}, os.Args[1:]...)...).Output()
	if err != nil { panic(err) }
	fmt.Print(string(out))
}

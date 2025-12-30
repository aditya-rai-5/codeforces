package main

import (
	"bufio"
	"fmt"
	"os"
	"sort"
)

var in = bufio.NewReader(os.Stdin)
var out = bufio.NewWriter(os.Stdout)

func solve() {
	var n int
	fmt.Fscan(in, &n)

	b := make([]int64, 2*n)
	for i := 0; i < 2*n; i++ {
		fmt.Fscan(in, &b[i])
	}

	// sort(b)
	sort.Slice(b, func(i, j int) bool {
		return b[i] < b[j]
	})

	a := make([]int64, 2*n+1)

	for i := 0; i <= n; i++ {
		a[2*i] = b[n+i-1]
	}

	for i := 0; i < n-1; i++ {
		a[2*i+1] = b[i]
	}

	var bigSum, smallSum int64

	for i := n - 1; i < 2*n; i++ {
		bigSum += b[i]
	}
	for i := 0; i < n-1; i++ {
		smallSum += b[i]
	}

	a[2*n-1] = bigSum - smallSum

	for i := 0; i < 2*n+1; i++ {
		fmt.Fprint(out, a[i], " ")
	}
	fmt.Fprintln(out)
}

func main() {
	defer out.Flush()

	var t int
	fmt.Fscan(in, &t)
	for t > 0 {
		solve()
		t--
	}
}

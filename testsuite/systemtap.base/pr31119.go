package main

func Foo[T any]() int { return 42 }

func main() {
	var p struct {
		Rates map[string]float64 `json:"rate_by_service"`
	}
	p.Rates = map[string]float64{"x": 1}
	println(Foo[struct {
		Rates map[string]float64 `json:"rate_by_service"`
	}]())
	println(len(p.Rates))
}

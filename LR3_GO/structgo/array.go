package structgo

import (
    "bufio"
    "encoding/binary"
    "fmt"
    "io"
    "strconv"
    "strings"
)

type Array struct {
    data     []string
    capacity int
    size     int
}

func NewArray(initialCapacity int) *Array {
    if initialCapacity <= 0 {
        initialCapacity = 10
    }
    return &Array{
        data:     make([]string, initialCapacity),
        capacity: initialCapacity,
        size:     0,
    }
}

func (a *Array) Create(capacity int) {
    if capacity > 0 {
        a.data = make([]string, capacity)
        a.capacity = capacity
    } else {
        a.data = nil
        a.capacity = 0
    }
    a.size = 0
}

func (a *Array) Resize(newCapacity int) error {
    if newCapacity < a.size {
        return fmt.Errorf("new capacity cannot be less than current size")
    }
    if newCapacity == a.capacity {
        return nil
    }
    if newCapacity == 0 {
        a.data = nil
        a.capacity = 0
        a.size = 0
        return nil
    }
    newData := make([]string, newCapacity)
    copy(newData, a.data[:a.size])
    a.data = newData
    a.capacity = newCapacity
    return nil
}

func (a *Array) Push(value string) {
    if a.size >= a.capacity {
        newCapacity := a.capacity * 2
        if a.capacity == 0 {
            newCapacity = 4
        }
        a.Resize(newCapacity)
    }
    a.data[a.size] = value
    a.size++
}

func (a *Array) Insert(index int, value string) error {
    if index < 0 || index > a.size {
        return fmt.Errorf("index out of range")
    }
    if a.size >= a.capacity {
        newCapacity := a.capacity * 2
        if a.capacity == 0 {
            newCapacity = 4
        }
        a.Resize(newCapacity)
    }
    for i := a.size; i > index; i-- {
        a.data[i] = a.data[i-1]
    }
    a.data[index] = value
    a.size++
    return nil
}

func (a *Array) Get(index int) (string, error) {
    if index < 0 || index >= a.size {
        return "", fmt.Errorf("index out of range")
    }
    return a.data[index], nil
}

func (a *Array) Remove(index int) error {
    if index < 0 || index >= a.size {
        return fmt.Errorf("index out of range")
    }
    for i := index; i < a.size-1; i++ {
        a.data[i] = a.data[i+1]
    }
    a.size--
    if a.size < a.capacity/4 && a.capacity > 4 {
        a.Resize(a.capacity / 2)
    }
    return nil
}

func (a *Array) Set(index int, value string) error {
    if index < 0 || index >= a.size {
        return fmt.Errorf("index out of range")
    }
    a.data[index] = value
    return nil
}

func (a *Array) Size() int {
    return a.size
}

func (a *Array) Length() int {
    return a.size
}

func (a *Array) Empty() bool {
    return a.size == 0
}

func (a *Array) Clear() {
    a.data = make([]string, a.capacity)
    a.size = 0
}

func (a *Array) Print() {
    fmt.Print("Массив: [")
    for i := 0; i < a.size; i++ {
        fmt.Print(a.data[i])
        if i < a.size-1 {
            fmt.Print(", ")
        }
    }
    fmt.Println("]")
}

func (a *Array) WriteToBinaryFile(writer io.Writer) error {
    binary.Write(writer, binary.LittleEndian, int32(a.size))
    binary.Write(writer, binary.LittleEndian, int32(a.capacity))
    for i := 0; i < a.size; i++ {
        strBytes := []byte(a.data[i])
        strLen := uint32(len(strBytes))
        binary.Write(writer, binary.LittleEndian, strLen)
        if strLen > 0 {
            writer.Write(strBytes)
        }
    }
    return nil
}

func (a *Array) ReadFromBinaryFile(reader io.Reader) error {
    var size, capacity int32
    binary.Read(reader, binary.LittleEndian, &size)
    binary.Read(reader, binary.LittleEndian, &capacity)
    a.size = int(size)
    a.capacity = int(capacity)
    if a.capacity > 0 {
        a.data = make([]string, a.capacity)
        for i := 0; i < a.size; i++ {
            var strLen uint32
            binary.Read(reader, binary.LittleEndian, &strLen)
            if strLen > 0 {
                strBytes := make([]byte, strLen)
                io.ReadFull(reader, strBytes)
                a.data[i] = string(strBytes)
            } else {
                a.data[i] = ""
            }
        }
    } else {
        a.data = nil
    }
    return nil
}

func (a *Array) WriteToTextStream(writer io.Writer) error {
    w := bufio.NewWriter(writer)
    w.WriteString(strconv.Itoa(a.size) + " ")
    for i := 0; i < a.size; i++ {
        value := a.data[i]
        w.WriteString(strconv.Itoa(len(value)) + " " + value + " ")
    }
    return w.Flush()
}

func (a *Array) ReadFromTextStream(reader io.Reader) error {
    scanner := bufio.NewScanner(reader)
    scanner.Split(bufio.ScanWords)
    if !scanner.Scan() {
        return fmt.Errorf("не удалось прочитать количество элементов")
    }
    size, err := strconv.Atoi(scanner.Text())
    if err != nil {
        return err
    }
    a.Clear()
    a.size = 0
    for i := 0; i < size; i++ {
        if !scanner.Scan() {
            return fmt.Errorf("не удалось прочитать длину элемента %d", i)
        }
        strLen, err := strconv.Atoi(scanner.Text())
        if err != nil {
            return err
        }
        if !scanner.Scan() {
            return fmt.Errorf("не удалось прочитать значение элемента %d", i)
        }
        value := scanner.Text()
        if len(value) != strLen {
            parts := []string{value}
            totalLen := len(value)
            for totalLen < strLen && scanner.Scan() {
                part := scanner.Text()
                parts = append(parts, part)
                totalLen += len(part) + 1
            }
            value = strings.Join(parts, " ")
        }
        a.Push(value)
    }
    return nil
}

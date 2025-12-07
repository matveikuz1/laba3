package structgo

import (
    "bufio"
    "encoding/binary"
    "fmt"
    "io"
    "strconv"
)

type Snode struct {
    Data string
    Next *Snode
}

type Stack struct {
    Top  *Snode
    Size int
}

func NewStack() *Stack {
    return &Stack{
        Top:  nil,
        Size: 0,
    }
}

func (s *Stack) Create() {
    s.Top = nil
    s.Size = 0
}

func (s *Stack) Push(value string) {
    newNode := &Snode{
        Data: value,
        Next: s.Top,
    }
    s.Top = newNode
    s.Size++
}

func (s *Stack) Pop() string {
    if s.Top == nil {
        panic("Stack is empty!")
    }
    delNode := s.Top
    value := delNode.Data
    s.Top = s.Top.Next
    s.Size--
    return value
}

func (s *Stack) Peek() string {
    if s.Top == nil {
        panic("Stack is empty!")
    }
    return s.Top.Data
}

func (s *Stack) Empty() bool {
    return s.Top == nil
}

func (s *Stack) GetSize() int {
    return s.Size
}

func (s *Stack) Clear() {
    for s.Top != nil {
        s.Pop()
    }
}

func (s *Stack) Print() {
    if s.Empty() {
        fmt.Println("Stack is empty")
        return
    }
    fmt.Print("Stack (top to bottom): ")
    current := s.Top
    for current != nil {
        fmt.Print(current.Data)
        if current.Next != nil {
            fmt.Print(" -> ")
        }
        current = current.Next
    }
    fmt.Println()
}

func (s *Stack) WriteToBinaryFile(writer io.Writer) error {
    temp := NewStack()
    current := s.Top
    for current != nil {
        temp.Push(current.Data)
        current = current.Next
    }
    binary.Write(writer, binary.LittleEndian, uint32(s.Size))
    current = temp.Top
    for current != nil {
        strBytes := []byte(current.Data)
        strLen := uint32(len(strBytes))
        binary.Write(writer, binary.LittleEndian, strLen)
        if strLen > 0 {
            writer.Write(strBytes)
        }
        current = current.Next
    }
    return nil
}

func (s *Stack) ReadFromBinaryFile(reader io.Reader) error {
    var size uint32
    binary.Read(reader, binary.LittleEndian, &size)
    s.Clear()
    for i := uint32(0); i < size; i++ {
        var strLen uint32
        binary.Read(reader, binary.LittleEndian, &strLen)
        if strLen > 0 {
            strBytes := make([]byte, strLen)
            io.ReadFull(reader, strBytes)
            s.Push(string(strBytes))
        } else {
            s.Push("")
        }
    }
    return nil
}

func (s *Stack) WriteToTextStream(writer io.Writer) error {
    temp := NewStack()
    current := s.Top
    for current != nil {
        temp.Push(current.Data)
        current = current.Next
    }
    w := bufio.NewWriter(writer)
    w.WriteString(fmt.Sprintf("%d ", s.Size))
    current = temp.Top
    for current != nil {
        w.WriteString(fmt.Sprintf("%d %s ", len(current.Data), current.Data))
        current = current.Next
    }
    return w.Flush()
}

func (s *Stack) ReadFromTextStream(reader io.Reader) error {
    scanner := bufio.NewScanner(reader)
    scanner.Split(bufio.ScanWords)
    if !scanner.Scan() {
        return fmt.Errorf("не удалось прочитать количество элементов")
    }
    size, err := strconv.Atoi(scanner.Text())
    if err != nil {
        return err
    }
    s.Clear()
    for i := 0; i < size; i++ {
        if !scanner.Scan() {
            return fmt.Errorf("не удалось прочитать длину элемента %d", i)
        }
        _, err := strconv.Atoi(scanner.Text())
        if err != nil {
            return err
        }
        if !scanner.Scan() {
            return fmt.Errorf("не удалось прочитать значение элемента %d", i)
        }
        value := scanner.Text()
        s.Push(value)
    }
    return nil
}

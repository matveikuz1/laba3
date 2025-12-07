package structgo

import (
    "bufio"
    "encoding/binary"
    "fmt"
    "io"
    "strconv"
)

type Qnode struct {
    Key  string
    Next *Qnode
}

type Queue struct {
    Head *Qnode
    Tail *Qnode
    size int
}

func NewQueue() *Queue {
    return &Queue{
        Head: nil,
        Tail: nil,
        size: 0,
    }
}

func (q *Queue) Create() {
    q.Head = nil
    q.Tail = nil
    q.size = 0
}

func (q *Queue) Push(data string) {
    newNode := &Qnode{
        Key:  data,
        Next: nil,
    }
    if q.Head == nil {
        q.Head = newNode
        q.Tail = newNode
    } else {
        q.Tail.Next = newNode
        q.Tail = newNode
    }
    q.size++
}

func (q *Queue) Pop() {
    if q.Head == nil {
        fmt.Println("Queue is empty.")
        return
    }
    deleteNode := q.Head
    if deleteNode == q.Tail {
        q.Head = nil
        q.Tail = nil
    } else {
        q.Head = q.Head.Next
    }
    q.size--
}

func (q *Queue) Size() int {
    return q.size
}

func (q *Queue) Clear() {
    for q.Head != nil {
        q.Pop()
    }
}

func (q *Queue) Peek() string {
    if q.Head == nil {
        panic("Queue is empty")
    }
    return q.Head.Key
}

func (q *Queue) Empty() bool {
    return q.Head == nil
}

func (q *Queue) Print() {
    if q.Head == nil {
        fmt.Println("Queue is empty")
        return
    }
    fmt.Print("Queue: ")
    current := q.Head
    for current != nil {
        fmt.Print(current.Key + " ")
        current = current.Next
    }
    fmt.Println()
}

func (q *Queue) WriteToBinaryFile(writer io.Writer) error {
    binary.Write(writer, binary.LittleEndian, uint32(q.size))
    current := q.Head
    for current != nil {
        strBytes := []byte(current.Key)
        strLen := uint32(len(strBytes))
        binary.Write(writer, binary.LittleEndian, strLen)
        if strLen > 0 {
            writer.Write(strBytes)
        }
        current = current.Next
    }
    return nil
}

func (q *Queue) ReadFromBinaryFile(reader io.Reader) error {
    var size uint32
    binary.Read(reader, binary.LittleEndian, &size)
    q.Clear()
    for i := uint32(0); i < size; i++ {
        var strLen uint32
        binary.Read(reader, binary.LittleEndian, &strLen)
        if strLen > 0 {
            strBytes := make([]byte, strLen)
            io.ReadFull(reader, strBytes)
            q.Push(string(strBytes))
        } else {
            q.Push("")
        }
    }
    return nil
}

func (q *Queue) WriteToTextStream(writer io.Writer) error {
    w := bufio.NewWriter(writer)
    w.WriteString(fmt.Sprintf("%d ", q.size))
    current := q.Head
    for current != nil {
        w.WriteString(fmt.Sprintf("%d %s ", len(current.Key), current.Key))
        current = current.Next
    }
    return w.Flush()
}

func (q *Queue) ReadFromTextStream(reader io.Reader) error {
    scanner := bufio.NewScanner(reader)
    scanner.Split(bufio.ScanWords)
    if !scanner.Scan() {
        return fmt.Errorf("не удалось прочитать количество элементов")
    }
    size, err := strconv.Atoi(scanner.Text())
    if err != nil {
        return err
    }
    q.Clear()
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
        q.Push(value)
    }
    return nil
}

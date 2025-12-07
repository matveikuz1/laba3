package structgo

import (
    "bufio"
    "encoding/binary"
    "fmt"
    "io"
    "strconv"
)

type LNode struct {
    Key  string
    Next *LNode
    Prev *LNode
}

type DoubleList struct {
    Head *LNode
    Tail *LNode
    size int
}

func NewDoubleList() *DoubleList {
    return &DoubleList{
        Head: nil,
        Tail: nil,
        size: 0,
    }
}

func (d *DoubleList) Create(key string) {
    d.Head = &LNode{Key: key, Next: nil, Prev: nil}
    d.Tail = d.Head
    d.size = 1
}

func (d *DoubleList) Init() {
    d.Head = nil
    d.Tail = nil
    d.size = 0
}

func CreateNode(key string) *LNode {
    return &LNode{Key: key, Next: nil, Prev: nil}
}

func (d *DoubleList) PushHead(value string) {
    newNode := CreateNode(value)
    newNode.Next = d.Head
    if d.Head != nil {
        d.Head.Prev = newNode
    }
    d.Head = newNode
    if d.Tail == nil {
        d.Tail = newNode
    }
    d.size++
}

func (d *DoubleList) PushTail(value string) {
    newNode := CreateNode(value)
    newNode.Prev = d.Tail
    if d.Tail != nil {
        d.Tail.Next = newNode
    }
    d.Tail = newNode
    if d.Head == nil {
        d.Head = newNode
    }
    d.size++
}

func (d *DoubleList) FindNode(value string) *LNode {
    current := d.Head
    for current != nil {
        if current.Key == value {
            return current
        }
        current = current.Next
    }
    return nil
}

func (d *DoubleList) Remove(value string) {
    targetNode := d.FindNode(value)
    if targetNode == nil {
        return
    }
    if targetNode.Prev != nil {
        targetNode.Prev.Next = targetNode.Next
    } else {
        d.Head = targetNode.Next
    }
    if targetNode.Next != nil {
        targetNode.Next.Prev = targetNode.Prev
    } else {
        d.Tail = targetNode.Prev
    }
    d.size--
}

func (d *DoubleList) RemoveHead() {
    if d.Head == nil {
        return
    }
    d.Head = d.Head.Next
    if d.Head != nil {
        d.Head.Prev = nil
    } else {
        d.Tail = nil
    }
    d.size--
}

func (d *DoubleList) RemoveTail() {
    if d.Tail == nil {
        return
    }
    d.Tail = d.Tail.Prev
    if d.Tail != nil {
        d.Tail.Next = nil
    } else {
        d.Head = nil
    }
    d.size--
}

func (d *DoubleList) GetNodeAt(index int) *LNode {
    if index < 0 {
        return nil
    }
    current := d.Head
    count := 0
    for current != nil {
        if count == index {
            return current
        }
        count++
        current = current.Next
    }
    return nil
}

func (d *DoubleList) InsertAfter(targetIndex int, newValue string) error {
    targetNode := d.GetNodeAt(targetIndex)
    if targetNode == nil {
        return fmt.Errorf("элемент с индексом %d не найден", targetIndex)
    }
    newNode := CreateNode(newValue)
    newNode.Next = targetNode.Next
    newNode.Prev = targetNode
    if targetNode.Next != nil {
        targetNode.Next.Prev = newNode
    }
    targetNode.Next = newNode
    if targetNode == d.Tail {
        d.Tail = newNode
    }
    d.size++
    return nil
}

func (d *DoubleList) InsertBefore(targetIndex int, newValue string) error {
    if targetIndex == 0 {
        d.PushHead(newValue)
        return nil
    }
    targetNode := d.GetNodeAt(targetIndex)
    if targetNode == nil {
        return fmt.Errorf("элемент с индексом %d не найден", targetIndex)
    }
    newNode := CreateNode(newValue)
    newNode.Next = targetNode
    newNode.Prev = targetNode.Prev
    targetNode.Prev.Next = newNode
    targetNode.Prev = newNode
    d.size++
    return nil
}

func (d *DoubleList) RemoveAfter(targetIndex int) error {
    targetNode := d.GetNodeAt(targetIndex)
    if targetNode == nil {
        return fmt.Errorf("элемент с индексом %d не найден", targetIndex)
    }
    if targetNode.Next == nil {
        return fmt.Errorf("нет элемента для удаления после индекса %d", targetIndex)
    }
    delNode := targetNode.Next
    targetNode.Next = delNode.Next
    if delNode.Next != nil {
        delNode.Next.Prev = targetNode
    } else {
        d.Tail = targetNode
    }
    d.size--
    return nil
}

func (d *DoubleList) RemoveBefore(targetIndex int) error {
    if targetIndex == 0 {
        return fmt.Errorf("нет элемента для удаления перед индексом 0")
    }
    targetNode := d.GetNodeAt(targetIndex)
    if targetNode == nil {
        return fmt.Errorf("элемент с индексом %д не найден", targetIndex)
    }
    if targetNode.Prev == nil {
        return fmt.Errorf("нет элемента для удаления перед индексом %д", targetIndex)
    }
    delNode := targetNode.Prev
    if delNode.Prev != nil {
        delNode.Prev.Next = targetNode
    } else {
        d.Head = targetNode
    }
    targetNode.Prev = delNode.Prev
    d.size--
    return nil
}

func (d *DoubleList) ReadHead() (string, error) {
    if d.Head == nil {
        return "", fmt.Errorf("список пуст")
    }
    return d.Head.Key, nil
}

func (d *DoubleList) ReadTail() (string, error) {
    if d.Tail == nil {
        return "", fmt.Errorf("список пуст")
    }
    return d.Tail.Key, nil
}

func (d *DoubleList) ReadAt(index int) (string, error) {
    if index < 0 {
        return "", fmt.Errorf("индекс отрицательный")
    }
    current := d.Head
    count := 0
    for current != nil {
        if count == index {
            return current.Key, nil
        }
        count++
        current = current.Next
    }
    return "", fmt.Errorf("индекс за пределами списка")
}

func (d *DoubleList) Contains(value string) bool {
    return d.FindNode(value) != nil
}

func (d *DoubleList) PrintForward() {
    fmt.Print("Список слева направо: ")
    current := d.Head
    for current != nil {
        fmt.Print(current.Key)
        if current.Next != nil {
            fmt.Print(" <-> ")
        }
        current = current.Next
    }
    fmt.Println()
}

func (d *DoubleList) Size() int {
    return d.size
}

func (d *DoubleList) Empty() bool {
    return d.Head == nil
}

func (d *DoubleList) Clear() {
    d.Init()
}

func (d *DoubleList) WriteToBinaryFile(writer io.Writer) error {
    binary.Write(writer, binary.LittleEndian, uint32(d.size))
    current := d.Head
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

func (d *DoubleList) ReadFromBinaryFile(reader io.Reader) error {
    var size uint32
    binary.Read(reader, binary.LittleEndian, &size)
    d.Clear()
    for i := uint32(0); i < size; i++ {
        var strLen uint32
        binary.Read(reader, binary.LittleEndian, &strLen)
        if strLen > 0 {
            strBytes := make([]byte, strLen)
            io.ReadFull(reader, strBytes)
            d.PushTail(string(strBytes))
        } else {
            d.PushTail("")
        }
    }
    return nil
}

func (d *DoubleList) WriteToTextStream(writer io.Writer) error {
    w := bufio.NewWriter(writer)
    w.WriteString(fmt.Sprintf("%d ", d.size))
    current := d.Head
    for current != nil {
        w.WriteString(fmt.Sprintf("%d %s ", len(current.Key), current.Key))
        current = current.Next
    }
    return w.Flush()
}

func (d *DoubleList) ReadFromTextStream(reader io.Reader) error {
    scanner := bufio.NewScanner(reader)
    scanner.Split(bufio.ScanWords)
    if !scanner.Scan() {
        return fmt.Errorf("не удалось прочитать количество элементов")
    }
    size, err := strconv.Atoi(scanner.Text())
    if err != nil {
        return err
    }
    d.Clear()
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
        d.PushTail(value)
    }
    return nil
}

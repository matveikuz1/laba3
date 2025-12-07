package structgo

import (
    "bufio"
    "encoding/binary"
    "fmt"
    "io"
    "strconv"
)

type FNode struct {
    Key  string
    Next *FNode
}

type ForwardList struct {
    Head *FNode
    Tail *FNode
    size int
}

func NewForwardList() *ForwardList {
    return &ForwardList{
        Head: nil,
        Tail: nil,
        size: 0,
    }
}

func CreateFNode(key string) *FNode {
    return &FNode{Key: key, Next: nil}
}

func (f *ForwardList) Create() {
    f.Head = nil
    f.Tail = nil
    f.size = 0
}

func (f *ForwardList) PushHead(value string) {
    newNode := CreateFNode(value)
    newNode.Next = f.Head
    f.Head = newNode
    if f.Tail == nil {
        f.Tail = newNode
    }
    f.size++
}

func (f *ForwardList) PushTail(value string) {
    newNode := CreateFNode(value)
    if f.Tail == nil {
        f.Head = newNode
        f.Tail = newNode
    } else {
        f.Tail.Next = newNode
        f.Tail = newNode
    }
    f.size++
}

func (f *ForwardList) FindNode(value string) *FNode {
    current := f.Head
    for current != nil {
        if current.Key == value {
            return current
        }
        current = current.Next
    }
    return nil
}

func (f *ForwardList) Remove(value string) {
    if f.Head == nil {
        return
    }
    if f.Head.Key == value {
        temp := f.Head
        f.Head = f.Head.Next
        if temp == f.Tail {
            f.Tail = nil
        }
        f.size--
        return
    }
    current := f.Head
    for current.Next != nil && current.Next.Key != value {
        current = current.Next
    }
    if current.Next != nil {
        temp := current.Next
        current.Next = current.Next.Next
        if temp == f.Tail {
            f.Tail = current
        }
        f.size--
    }
}

func (f *ForwardList) RemoveHead() {
    if f.Head == nil {
        return
    }
    temp := f.Head
    f.Head = f.Head.Next
    if temp == f.Tail {
        f.Tail = nil
    }
    f.size--
}

func (f *ForwardList) RemoveTail() {
    if f.Head == nil {
        return
    }
    if f.Head == f.Tail {
        f.Head = nil
        f.Tail = nil
        f.size = 0
        return
    }
    current := f.Head
    for current.Next != f.Tail {
        current = current.Next
    }
    f.Tail = current
    f.Tail.Next = nil
    f.size--
}

func (f *ForwardList) GetNodeAt(index int) *FNode {
    if index < 0 {
        return nil
    }
    current := f.Head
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

func (f *ForwardList) InsertAfter(targetIndex int, newValue string) error {
    targetNode := f.GetNodeAt(targetIndex)
    if targetNode == nil {
        return fmt.Errorf("элемент с индексом %d не найден", targetIndex)
    }
    newNode := CreateFNode(newValue)
    newNode.Next = targetNode.Next
    targetNode.Next = newNode
    if targetNode == f.Tail {
        f.Tail = newNode
    }
    f.size++
    return nil
}

func (f *ForwardList) InsertBefore(targetIndex int, newValue string) error {
    if targetIndex == 0 {
        f.PushHead(newValue)
        return nil
    }
    targetNode := f.GetNodeAt(targetIndex)
    if targetNode == nil {
        return fmt.Errorf("элемент с индексом %d не найден", targetIndex)
    }
    prevNode := f.GetNodeAt(targetIndex - 1)
    if prevNode == nil {
        return fmt.Errorf("не удалось найти предыдущий элемент")
    }
    newNode := CreateFNode(newValue)
    prevNode.Next = newNode
    newNode.Next = targetNode
    f.size++
    return nil
}

func (f *ForwardList) RemoveAfter(targetIndex int) error {
    targetNode := f.GetNodeAt(targetIndex)
    if targetNode == nil || targetNode.Next == nil {
        return fmt.Errorf("нет элемента для удаления после индекса %d", targetIndex)
    }
    temp := targetNode.Next
    targetNode.Next = temp.Next
    if temp == f.Tail {
        f.Tail = targetNode
    }
    f.size--
    return nil
}

func (f *ForwardList) RemoveBefore(targetIndex int) error {
    if targetIndex == 0 {
        return fmt.Errorf("нет элемента для удаления перед индексом 0")
    }
    if targetIndex == 1 {
        f.RemoveHead()
        return nil
    }
    targetNode := f.GetNodeAt(targetIndex)
    if targetNode == nil {
        return fmt.Errorf("элемент с индексом %d не найден", targetIndex)
    }
    delNode := f.GetNodeAt(targetIndex - 1)
    if delNode == nil {
        return fmt.Errorf("не удалось найти элемент для удаления")
    }
    prevNode := f.GetNodeAt(targetIndex - 2)
    if prevNode == nil {
        f.Head = delNode.Next
    } else {
        prevNode.Next = targetNode
    }
    f.size--
    return nil
}

func (f *ForwardList) ReadHead() (string, error) {
    if f.Head == nil {
        return "", fmt.Errorf("список пуст")
    }
    return f.Head.Key, nil
}

func (f *ForwardList) ReadTail() (string, error) {
    if f.Tail == nil {
        return "", fmt.Errorf("список пуст")
    }
    return f.Tail.Key, nil
}

func (f *ForwardList) ReadAt(index int) (string, error) {
    if index < 0 {
        return "", fmt.Errorf("индекс отрицательный")
    }
    current := f.Head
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

func (f *ForwardList) FindPosition(value string) int {
    current := f.Head
    position := 0
    for current != nil {
        if current.Key == value {
            return position
        }
        position++
        current = current.Next
    }
    return -1
}

func (f *ForwardList) Contains(value string) bool {
    return f.FindNode(value) != nil
}

func (f *ForwardList) Print() {
    fmt.Print("Список: ")
    current := f.Head
    for current != nil {
        fmt.Print(current.Key)
        if current.Next != nil {
            fmt.Print(" -> ")
        }
        current = current.Next
    }
    fmt.Println()
}

func (f *ForwardList) Size() int {
    return f.size
}

func (f *ForwardList) Empty() bool {
    return f.Head == nil
}

func (f *ForwardList) Clear() {
    f.Create()
}

func (f *ForwardList) WriteToBinaryFile(writer io.Writer) error {
    binary.Write(writer, binary.LittleEndian, uint32(f.size))
    current := f.Head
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

func (f *ForwardList) ReadFromBinaryFile(reader io.Reader) error {
    var size uint32
    binary.Read(reader, binary.LittleEndian, &size)
    f.Clear()
    for i := uint32(0); i < size; i++ {
        var strLen uint32
        binary.Read(reader, binary.LittleEndian, &strLen)
        if strLen > 0 {
            strBytes := make([]byte, strLen)
            io.ReadFull(reader, strBytes)
            f.PushTail(string(strBytes))
        } else {
            f.PushTail("")
        }
    }
    return nil
}

func (f *ForwardList) WriteToTextStream(writer io.Writer) error {
    w := bufio.NewWriter(writer)
    w.WriteString(fmt.Sprintf("%d ", f.size))
    current := f.Head
    for current != nil {
        w.WriteString(fmt.Sprintf("%d %s ", len(current.Key), current.Key))
        current = current.Next
    }
    return w.Flush()
}

func (f *ForwardList) ReadFromTextStream(reader io.Reader) error {
    scanner := bufio.NewScanner(reader)
    scanner.Split(bufio.ScanWords)
    if !scanner.Scan() {
        return fmt.Errorf("не удалось прочитать количество элементов")
    }
    size, err := strconv.Atoi(scanner.Text())
    if err != nil {
        return err
    }
    f.Clear()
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
        f.PushTail(value)
    }
    return nil
}

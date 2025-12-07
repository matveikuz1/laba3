package structgo

import (
    "bufio"
    "encoding/binary"
    "fmt"
    "io"
    "strconv"
)

type HNode struct {
    key  string
    data int
    next *HNode
}

type HTable struct {
    capacity int
    size     int
    buckets  []*HNode
}

type OACell struct {
    state int
    key   string
    value int
}

const (
    EMPTY    = 0
    OCCUPIED = 1
    DELETED  = 2
)

type OATable struct {
    capacity int
    size     int
    cells    []OACell
}

func NewHNode(key string, data int) *HNode {
    return &HNode{
        key:  key,
        data: data,
        next: nil,
    }
}

func NewHTable(capacity int) *HTable {
    return &HTable{
        capacity: capacity,
        size:     0,
        buckets:  make([]*HNode, capacity),
    }
}

func NewOATable(capacity int) *OATable {
    cells := make([]OACell, capacity)
    for i := range cells {
        cells[i].state = EMPTY
    }
    return &OATable{
        capacity: capacity,
        size:     0,
        cells:    cells,
    }
}

func (ht *HTable) hashFunction(key string) int {
    hash := 0
    for _, c := range key {
        hash = (hash*31 + int(c)) % ht.capacity
    }
    return hash
}

func (ht *HTable) Contains(key string) bool {
    index := ht.hashFunction(key)
    curr := ht.buckets[index]
    for curr != nil {
        if curr.key == key {
            return true
        }
        curr = curr.next
    }
    return false
}

func (ht *HTable) Insert(key string, value int) bool {
    index := ht.hashFunction(key)
    curr := ht.buckets[index]
    for curr != nil {
        if curr.key == key {
            return false
        }
        curr = curr.next
    }
    newNode := NewHNode(key, value)
    newNode.next = ht.buckets[index]
    ht.buckets[index] = newNode
    ht.size++
    return true
}

func (ht *HTable) Remove(key string) bool {
    index := ht.hashFunction(key)
    curr := ht.buckets[index]
    var prev *HNode = nil
    for curr != nil {
        if curr.key == key {
            if prev == nil {
                ht.buckets[index] = curr.next
            } else {
                prev.next = curr.next
            }
            ht.size--
            return true
        }
        prev = curr
        curr = curr.next
    }
    return false
}

func (ht *HTable) GetValue(key string) (int, bool) {
    index := ht.hashFunction(key)
    curr := ht.buckets[index]
    for curr != nil {
        if curr.key == key {
            return curr.data, true
        }
        curr = curr.next
    }
    return -1, false
}

func (ht *HTable) PrintTable() {
    fmt.Printf("Hash Table (Chaining) - size: %d\n", ht.size)
    for i := 0; i < ht.capacity; i++ {
        fmt.Printf("Bucket %d: ", i)
        curr := ht.buckets[i]
        for curr != nil {
            fmt.Printf("%s(%d) -> ", curr.key, curr.data)
            curr = curr.next
        }
        fmt.Println("nil")
    }
}

func (ht *HTable) Clear() {
    for i := 0; i < ht.capacity; i++ {
        ht.buckets[i] = nil
    }
    ht.size = 0
}

func (ht *HTable) GetSize() int {
    return ht.size
}

func (ht *HTable) GetCapacity() int {
    return ht.capacity
}

func (ht *HTable) GetAllElements() []struct {
    Key   string
    Value int
} {
    result := make([]struct {
        Key   string
        Value int
    }, 0, ht.size)
    for i := 0; i < ht.capacity; i++ {
        curr := ht.buckets[i]
        for curr != nil {
            if curr.key != "" {
                result = append(result, struct {
                    Key   string
                    Value int
                }{
                    Key:   curr.key,
                    Value: curr.data,
                })
            }
            curr = curr.next
        }
    }
    return result
}

func (ht *HTable) WriteToBinaryFile(writer io.Writer) error {
    binary.Write(writer, binary.LittleEndian, uint32(ht.size))
    binary.Write(writer, binary.LittleEndian, uint32(ht.capacity))
    for i := 0; i < ht.capacity; i++ {
        curr := ht.buckets[i]
        for curr != nil {
            keyBytes := []byte(curr.key)
            keyLength := uint32(len(keyBytes))
            binary.Write(writer, binary.LittleEndian, keyLength)
            if keyLength > 0 {
                writer.Write(keyBytes)
            }
            binary.Write(writer, binary.LittleEndian, int32(curr.data))
            curr = curr.next
        }
    }
    return nil
}

func (ht *HTable) ReadFromBinaryFile(reader io.Reader) error {
    var elementCount, tableCapacity uint32
    binary.Read(reader, binary.LittleEndian, &elementCount)
    binary.Read(reader, binary.LittleEndian, &tableCapacity)
    ht.Clear()
    ht.capacity = int(tableCapacity)
    ht.buckets = make([]*HNode, ht.capacity)
    for i := 0; i < int(elementCount); i++ {
        var keyLength uint32
        binary.Read(reader, binary.LittleEndian, &keyLength)
        keyBytes := make([]byte, keyLength)
        if keyLength > 0 {
            io.ReadFull(reader, keyBytes)
        }
        var value int32
        binary.Read(reader, binary.LittleEndian, &value)
        ht.Insert(string(keyBytes), int(value))
    }
    return nil
}

func (ht *HTable) WriteToTextStream(writer io.Writer) error {
    w := bufio.NewWriter(writer)
    w.WriteString(fmt.Sprintf("%d %d ", ht.size, ht.capacity))
    for i := 0; i < ht.capacity; i++ {
        curr := ht.buckets[i]
        for curr != nil {
            w.WriteString(fmt.Sprintf("%d %s %d ", len(curr.key), curr.key, curr.data))
            curr = curr.next
        }
    }
    return w.Flush()
}

func (ht *HTable) ReadFromTextStream(reader io.Reader) error {
    scanner := bufio.NewScanner(reader)
    scanner.Split(bufio.ScanWords)
    if !scanner.Scan() {
        return fmt.Errorf("не удалось прочитать размер")
    }
    size, err := strconv.Atoi(scanner.Text())
    if err != nil {
        return err
    }
    if !scanner.Scan() {
        return fmt.Errorf("не удалось прочитать емкость")
    }
    capacity, err := strconv.Atoi(scanner.Text())
    if err != nil {
        return err
    }
    ht.Clear()
    ht.capacity = capacity
    ht.buckets = make([]*HNode, ht.capacity)
    for i := 0; i < size; i++ {
        if !scanner.Scan() {
            return fmt.Errorf("не удалось прочитать длину ключа %d", i)
        }
        _, err := strconv.Atoi(scanner.Text())
        if err != nil {
            return err
        }
        if !scanner.Scan() {
            return fmt.Errorf("не удалось прочитать ключ %d", i)
        }
        key := scanner.Text()
        if !scanner.Scan() {
            return fmt.Errorf("не удалось прочитать значение %d", i)
        }
        value, err := strconv.Atoi(scanner.Text())
        if err != nil {
            return err
        }
        ht.Insert(key, value)
    }
    return nil
}

func (oa *OATable) hashFunction(key string) int {
    hash := 0
    for _, c := range key {
        hash = (hash*31 + int(c)) % oa.capacity
    }
    return hash
}

func (oa *OATable) findSlot(key string) int {
    index := oa.hashFunction(key)
    startIndex := index
    firstDeleted := -1
    for i := 0; i < oa.capacity; i++ {
        if oa.cells[index].state == OCCUPIED && oa.cells[index].key == key {
            return index
        }
        if oa.cells[index].state == EMPTY {
            if firstDeleted != -1 {
                return firstDeleted
            }
            return index
        }
        if oa.cells[index].state == DELETED && firstDeleted == -1 {
            firstDeleted = index
        }
        index = (index + 1) % oa.capacity
        if index == startIndex {
            break
        }
    }
    if firstDeleted != -1 {
        return firstDeleted
    }
    return -1
}

func (oa *OATable) ContainsOA(key string) bool {
    index := oa.findSlot(key)
    return index != -1 && oa.cells[index].state == OCCUPIED && oa.cells[index].key == key
}

func (oa *OATable) InsertOA(key string, value int) bool {
    if oa.size >= oa.capacity {
        fmt.Println("Hash table is full!")
        return false
    }
    index := oa.findSlot(key)
    if index == -1 {
        fmt.Println("No available slot found!")
        return false
    }
    if oa.cells[index].state == OCCUPIED && oa.cells[index].key == key {
        return false
    }
    oa.cells[index].key = key
    oa.cells[index].value = value
    oa.cells[index].state = OCCUPIED
    oa.size++
    return true
}

func (oa *OATable) RemoveOA(key string) bool {
    index := oa.findSlot(key)
    if index != -1 && oa.cells[index].state == OCCUPIED && oa.cells[index].key == key {
        oa.cells[index].state = DELETED
        oa.cells[index].key = ""
        oa.cells[index].value = 0
        oa.size--
        return true
    }
    return false
}

func (oa *OATable) GetValueOA(key string) (int, bool) {
    index := oa.findSlot(key)
    if index != -1 && oa.cells[index].state == OCCUPIED && oa.cells[index].key == key {
        return oa.cells[index].value, true
    }
    return -1, false
}

func (oa *OATable) Resize(newCapacity int) bool {
    if newCapacity <= oa.size {
        fmt.Printf("New capacity must be greater than current size (%d)\n", oa.size)
        return false
    }
    oldCells := oa.cells
    oldCapacity := oa.capacity
    oa.capacity = newCapacity
    oa.size = 0
    oa.cells = make([]OACell, newCapacity)
    for i := 0; i < newCapacity; i++ {
        oa.cells[i].state = EMPTY
    }
    for i := 0; i < oldCapacity; i++ {
        if oldCells[i].state == OCCUPIED {
            oa.InsertOA(oldCells[i].key, oldCells[i].value)
        }
    }
    return true
}

func (oa *OATable) PrintOATable() {
    fmt.Printf("Hash Table (Open Addressing) - size: %d\n", oa.size)
    for i := 0; i < oa.capacity; i++ {
        fmt.Printf("Slot %d: ", i)
        switch oa.cells[i].state {
        case OCCUPIED:
            fmt.Printf("%s(%d)", oa.cells[i].key, oa.cells[i].value)
        case DELETED:
            fmt.Print("DELETED")
        case EMPTY:
            fmt.Print("EMPTY")
        }
        fmt.Println()
    }
}

func (oa *OATable) Clear() {
    for i := 0; i < oa.capacity; i++ {
        oa.cells[i].state = EMPTY
        oa.cells[i].key = ""
        oa.cells[i].value = 0
    }
    oa.size = 0
}

func (oa *OATable) GetSizeOA() int {
    return oa.size
}

func (oa *OATable) GetCapacity() int {
    return oa.capacity
}

func (oa *OATable) GetAllOccupiedElements() []struct {
    Key   string
    Value int
} {
    result := make([]struct {
        Key   string
        Value int
    }, 0, oa.size)
    for i := 0; i < oa.capacity; i++ {
        if oa.cells[i].state == OCCUPIED {
            result = append(result, struct {
                Key   string
                Value int
            }{
                Key:   oa.cells[i].key,
                Value: oa.cells[i].value,
            })
        }
    }
    return result
}

func (oa *OATable) WriteToBinaryFile(writer io.Writer) error {
    occupiedCount := 0
    for i := 0; i < oa.capacity; i++ {
        if oa.cells[i].state == OCCUPIED {
            occupiedCount++
        }
    }
    binary.Write(writer, binary.LittleEndian, uint32(occupiedCount))
    binary.Write(writer, binary.LittleEndian, uint32(oa.capacity))
    for i := 0; i < oa.capacity; i++ {
        if oa.cells[i].state == OCCUPIED {
            keyBytes := []byte(oa.cells[i].key)
            keyLength := uint32(len(keyBytes))
            binary.Write(writer, binary.LittleEndian, keyLength)
            if keyLength > 0 {
                writer.Write(keyBytes)
            }
            binary.Write(writer, binary.LittleEndian, int32(oa.cells[i].value))
        }
    }
    return nil
}

func (oa *OATable) ReadFromBinaryFile(reader io.Reader) error {
    var occupiedCount, tableCapacity uint32
    binary.Read(reader, binary.LittleEndian, &occupiedCount)
    binary.Read(reader, binary.LittleEndian, &tableCapacity)
    oa.Clear()
    oa.capacity = int(tableCapacity)
    oa.cells = make([]OACell, oa.capacity)
    for i := 0; i < oa.capacity; i++ {
        oa.cells[i].state = EMPTY
    }
    for i := 0; i < int(occupiedCount); i++ {
        var keyLength uint32
        binary.Read(reader, binary.LittleEndian, &keyLength)
        keyBytes := make([]byte, keyLength)
        if keyLength > 0 {
            io.ReadFull(reader, keyBytes)
        }
        var value int32
        binary.Read(reader, binary.LittleEndian, &value)
        key := string(keyBytes)
        if key != "" {
            oa.InsertOA(key, int(value))
        } else {
            oa.InsertOA("", int(value))
        }
    }
    return nil
}

func (oa *OATable) WriteToTextStream(writer io.Writer) error {
    w := bufio.NewWriter(writer)
    occupiedCount := 0
    for i := 0; i < oa.capacity; i++ {
        if oa.cells[i].state == OCCUPIED {
            occupiedCount++
        }
    }
    w.WriteString(fmt.Sprintf("%d %d ", occupiedCount, oa.capacity))
    for i := 0; i < oa.capacity; i++ {
        if oa.cells[i].state == OCCUPIED {
            w.WriteString(fmt.Sprintf("%d %s %d ", len(oa.cells[i].key), oa.cells[i].key, oa.cells[i].value))
        }
    }
    return w.Flush()
}

func (oa *OATable) ReadFromTextStream(reader io.Reader) error {
    scanner := bufio.NewScanner(reader)
    scanner.Split(bufio.ScanWords)
    if !scanner.Scan() {
        return fmt.Errorf("не удалось прочитать количество занятых ячеек")
    }
    occupiedCount, err := strconv.Atoi(scanner.Text())
    if err != nil {
        return err
    }
    if !scanner.Scan() {
        return fmt.Errorf("не удалось прочитать емкость")
    }
    capacity, err := strconv.Atoi(scanner.Text())
    if err != nil {
        return err
    }
    oa.Clear()
    oa.capacity = capacity
    oa.cells = make([]OACell, oa.capacity)
    for i := 0; i < oa.capacity; i++ {
        oa.cells[i].state = EMPTY
    }
    for i := 0; i < occupiedCount; i++ {
        if !scanner.Scan() {
            return fmt.Errorf("не удалось прочитать длину ключа %d", i)
        }
        _, err := strconv.Atoi(scanner.Text())
        if err != nil {
            return err
        }
        if !scanner.Scan() {
            return fmt.Errorf("не удалось прочитать ключ %d", i)
        }
        key := scanner.Text()
        if !scanner.Scan() {
            return fmt.Errorf("не удалось прочитать значение %d", i)
        }
        value, err := strconv.Atoi(scanner.Text())
        if err != nil {
            return err
        }
        oa.InsertOA(key, value)
    }
    return nil
}

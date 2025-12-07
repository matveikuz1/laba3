package main

import (
    "bufio"
    "encoding/binary"
    "fmt"
    "os"
    "strconv"
    "strings"
    "io"
    "myproject/structgo"
)

const (
    BINARY = true
    TEXT = false
)

var (
    arrays          = make(map[string]*structgo.Array)
    forwardLists    = make(map[string]*structgo.ForwardList)
    doubleLists     = make(map[string]*structgo.DoubleList)
    stacks          = make(map[string]*structgo.Stack)
    queues          = make(map[string]*structgo.Queue)
    hashTablesChain = make(map[string]*structgo.HTable)
    hashTablesOA    = make(map[string]*structgo.OATable)
    
    currFilename    = ""
    fileFormat      = BINARY
)

type CommandHandler func(params []string)

var commandHandlers = make(map[string]CommandHandler)

func getFilenameWithExtension() string {
    if currFilename == "" {
        return ""
    }
    filename := currFilename
    if !strings.Contains(filename, ".") {
        if fileFormat == BINARY {
            filename += ".bin"
        } else {
            filename += ".txt"
        }
    }
    return filename
}

func writeStringBinary(writer *bufio.Writer, str string) error {
    strBytes := []byte(str)
    strLen := uint32(len(strBytes))
    binary.Write(writer, binary.LittleEndian, strLen)
    if strLen > 0 {
        _, err := writer.Write(strBytes)
        return err
    }
    return nil
}

func saveToBinaryFile() error {
    filename := getFilenameWithExtension()
    if filename == "" {
        return fmt.Errorf("имя файла не установлено")
    }
    file, err := os.Create(filename)
    if err != nil {
        return fmt.Errorf("не удалось создать файл %s: %v", filename, err)
    }
    defer file.Close()
    writer := bufio.NewWriter(file)
    arrayCount := uint32(len(arrays))
    binary.Write(writer, binary.LittleEndian, arrayCount)
    for name, arr := range arrays {
        writeStringBinary(writer, "ARRAY")
        writeStringBinary(writer, name)
        arr.WriteToBinaryFile(writer)
    }
    flistCount := uint32(len(forwardLists))
    binary.Write(writer, binary.LittleEndian, flistCount)
    for name, list := range forwardLists {
        writeStringBinary(writer, "ONELIST")
        writeStringBinary(writer, name)
        list.WriteToBinaryFile(writer)
    }
    dlistCount := uint32(len(doubleLists))
    binary.Write(writer, binary.LittleEndian, dlistCount)
    for name, list := range doubleLists {
        writeStringBinary(writer, "TWOLIST")
        writeStringBinary(writer, name)
        list.WriteToBinaryFile(writer)
    }
    stackCount := uint32(len(stacks))
    binary.Write(writer, binary.LittleEndian, stackCount)
    for name, stack := range stacks {
        writeStringBinary(writer, "STACK")
        writeStringBinary(writer, name)
        stack.WriteToBinaryFile(writer)
    }
    queueCount := uint32(len(queues))
    binary.Write(writer, binary.LittleEndian, queueCount)
    for name, queue := range queues {
        writeStringBinary(writer, "QUEUE")
        writeStringBinary(writer, name)
        queue.WriteToBinaryFile(writer)
    }
    hashChainCount := uint32(len(hashTablesChain))
    binary.Write(writer, binary.LittleEndian, hashChainCount)
    for name, ht := range hashTablesChain {
        writeStringBinary(writer, "HASH_CHAIN")
        writeStringBinary(writer, name)
        ht.WriteToBinaryFile(writer)
    }
    hashOACount := uint32(len(hashTablesOA))
    binary.Write(writer, binary.LittleEndian, hashOACount)
    for name, ht := range hashTablesOA {
        writeStringBinary(writer, "HASH_OA")
        writeStringBinary(writer, name)
        ht.WriteToBinaryFile(writer)
    }
    return writer.Flush()
}

func saveToTextFile() error {
    filename := getFilenameWithExtension()
    if filename == "" {
        return fmt.Errorf("имя файла не установлено")
    }
    file, err := os.Create(filename)
    if err != nil {
        return fmt.Errorf("не удалось создать файл %s: %v", filename, err)
    }
    defer file.Close()
    writer := bufio.NewWriter(file)
    writer.WriteString(fmt.Sprintf("ARRAYS %d\n", len(arrays)))
    for name, arr := range arrays {
        writer.WriteString(fmt.Sprintf("ARRAY %s %d ", name, arr.Length()))
        arr.WriteToTextStream(writer)
        writer.WriteString("\n")
    }
    writer.WriteString(fmt.Sprintf("FLISTS %d\n", len(forwardLists)))
    for name, list := range forwardLists {
        writer.WriteString(fmt.Sprintf("FLIST %s %d ", name, list.Size()))
        list.WriteToTextStream(writer)
        writer.WriteString("\n")
    }
    writer.WriteString(fmt.Sprintf("DLISTS %d\n", len(doubleLists)))
    for name, list := range doubleLists {
        writer.WriteString(fmt.Sprintf("DLIST %s %d ", name, list.Size()))
        list.WriteToTextStream(writer)
        writer.WriteString("\n")
    }
    writer.WriteString(fmt.Sprintf("STACKS %d\n", len(stacks)))
    for name, stack := range stacks {
        writer.WriteString(fmt.Sprintf("STACK %s ", name))
        stack.WriteToTextStream(writer)
        writer.WriteString("\n")
    }
    writer.WriteString(fmt.Sprintf("QUEUES %d\n", len(queues)))
    for name, queue := range queues {
        writer.WriteString(fmt.Sprintf("QUEUE %s ", name))
        queue.WriteToTextStream(writer)
        writer.WriteString("\n")
    }
    writer.WriteString(fmt.Sprintf("HASH_CHAINS %d\n", len(hashTablesChain)))
    for name, ht := range hashTablesChain {
        writer.WriteString(fmt.Sprintf("HASH_CHAIN %s %d %d ", name, ht.GetSize(), ht.GetCapacity()))
        elements := ht.GetAllElements()
        for _, elem := range elements {
            writer.WriteString(fmt.Sprintf("%d %s %d ", len(elem.Key), elem.Key, elem.Value))
        }
        writer.WriteString("\n")
    }
    writer.WriteString(fmt.Sprintf("HASH_OAS %d\n", len(hashTablesOA)))
    for name, ht := range hashTablesOA {
        writer.WriteString(fmt.Sprintf("HASH_OA %s ", name))
        elements := ht.GetAllOccupiedElements()
        writer.WriteString(fmt.Sprintf("%d %d ", len(elements), ht.GetCapacity()))
        for _, elem := range elements {
            writer.WriteString(fmt.Sprintf("%d %s %d ", len(elem.Key), elem.Key, elem.Value))
        }
        writer.WriteString("\n")
    }
    return writer.Flush()
}

func saveToFile() {
    if currFilename == "" {
        return
    }
    var err error
    if fileFormat == BINARY {
        err = saveToBinaryFile()
    } else {
        err = saveToTextFile()
    }
    if err != nil {
        fmt.Printf("Ошибка сохранения: %v\n", err)
    }
}

func MCREATE(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    capacity := 10
    if len(params) > 2 {
        if cap, err := strconv.Atoi(params[2]); err == nil {
            capacity = cap
        }
    }
    arrays[name] = structgo.NewArray(capacity)
    saveToFile()
    fmt.Printf("Массив '%s' создан\n", name)
}

func MPUSH(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    value := params[2]
    arr, exists := arrays[name]
    if !exists {
        fmt.Printf("Ошибка: массив '%s' не найден\n", name)
        return
    }
    arr.Push(value)
    saveToFile()
    fmt.Printf("Элемент добавлен в массив '%s'\n", name)
}

func MINSERT(params []string) {
    if len(params) < 4 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    index, err := strconv.Atoi(params[2])
    if err != nil {
        fmt.Println("Ошибка: неверный индекс")
        return
    }
    value := params[3]
    arr, exists := arrays[name]
    if !exists {
        fmt.Printf("Ошибка: массив '%s' не найден\n", name)
        return
    }
    if err := arr.Insert(index, value); err != nil {
        fmt.Printf("Ошибка: %v\n", err)
        return
    }
    saveToFile()
    fmt.Printf("Элемент вставлен в массив '%s'\n", name)
}

func MDEL(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    index, err := strconv.Atoi(params[2])
    if err != nil {
        fmt.Println("Ошибка: неверный индекс")
        return
    }
    arr, exists := arrays[name]
    if !exists {
        fmt.Printf("Ошибка: массив '%s' не найден\n", name)
        return
    }
    if err := arr.Remove(index); err != nil {
        fmt.Printf("Ошибка: %v\n", err)
        return
    }
    saveToFile()
    fmt.Printf("Элемент удален из массива '%s'\n", name)
}

func MGET(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    index, err := strconv.Atoi(params[2])
    if err != nil {
        fmt.Println("Ошибка: неверный индекс")
        return
    }
    arr, exists := arrays[name]
    if !exists {
        fmt.Printf("Ошибка: массив '%s' не найден\n", name)
        return
    }
    value, err := arr.Get(index)
    if err != nil {
        fmt.Printf("Ошибка: %v\n", err)
        return
    }
    fmt.Println(value)
}

func MSET(params []string) {
    if len(params) < 4 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    index, err := strconv.Atoi(params[2])
    if err != nil {
        fmt.Println("Ошибка: неверный индекс")
        return
    }
    value := params[3]
    arr, exists := arrays[name]
    if !exists {
        fmt.Printf("Ошибка: массив '%s' не найден\n", name)
        return
    }
    if err := arr.Set(index, value); err != nil {
        fmt.Printf("Ошибка: %v\n", err)
        return
    }
    saveToFile()
    fmt.Printf("Элемент заменен в массиве '%s'\n", name)
}

func MSIZE(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    arr, exists := arrays[name]
    if !exists {
        fmt.Printf("Ошибка: массив '%s' не найден\n", name)
        return
    }
    fmt.Println(arr.Size())
}

func PRINT(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    if arr, exists := arrays[name]; exists {
        arr.Print()
    } else if list, exists := forwardLists[name]; exists {
        list.Print()
    } else if list, exists := doubleLists[name]; exists {
        list.PrintForward()
    } else if stack, exists := stacks[name]; exists {
        stack.Print()
    } else if queue, exists := queues[name]; exists {
        queue.Print()
    } else if ht, exists := hashTablesChain[name]; exists {
        ht.PrintTable()
    } else if ht, exists := hashTablesOA[name]; exists {
        ht.PrintOATable()
    } else {
        fmt.Printf("Ошибка: структура '%s' не найдена\n", name)
    }
}

func FCREATE(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    forwardLists[name] = structgo.NewForwardList()
    saveToFile()
    fmt.Printf("Односвязный список '%s' создан\n", name)
}

func FPUSHHEAD(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    value := params[2]
    list, exists := forwardLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    list.PushHead(value)
    saveToFile()
    fmt.Printf("Элемент добавлен в голову списка '%s'\n", name)
}

func FPUSHTAIL(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    value := params[2]
    list, exists := forwardLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    list.PushTail(value)
    saveToFile()
    fmt.Printf("Элемент добавлен в хвост списка '%s'\n", name)
}

func FINSERTBEFORE(params []string) {
    if len(params) < 4 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    index, err := strconv.Atoi(params[2])
    if err != nil {
        fmt.Println("Ошибка: неверный индекс")
        return
    }
    value := params[3]
    list, exists := forwardLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    if err := list.InsertBefore(index, value); err != nil {
        fmt.Printf("Ошибка: %v\n", err)
        return
    }
    saveToFile()
    fmt.Printf("Элемент вставлен перед индексом %d в списке '%s'\n", index, name)
}

func FINSERTAFTER(params []string) {
    if len(params) < 4 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    index, err := strconv.Atoi(params[2])
    if err != nil {
        fmt.Println("Ошибка: неверный индекс")
        return
    }
    value := params[3]
    list, exists := forwardLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    if err := list.InsertAfter(index, value); err != nil {
        fmt.Printf("Ошибка: %v\n", err)
        return
    }
    saveToFile()
    fmt.Printf("Элемент вставлен после индекса %d в списке '%s'\n", index, name)
}

func FDELHEAD(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    list, exists := forwardLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    list.RemoveHead()
    saveToFile()
    fmt.Printf("Голова списка '%s' удалена\n", name)
}

func FDELTAIL(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    list, exists := forwardLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    list.RemoveTail()
    saveToFile()
    fmt.Printf("Хвост списка '%s' удален\n", name)
}

func FDELBEFORE(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    index, err := strconv.Atoi(params[2])
    if err != nil {
        fmt.Println("Ошибка: неверный индекс")
        return
    }
    list, exists := forwardLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    if err := list.RemoveBefore(index); err != nil {
        fmt.Printf("Ошибка: %v\n", err)
        return
    }
    saveToFile()
    fmt.Printf("Элемент перед индексом %d удален из списка '%s'\n", index, name)
}

func FDELAFTER(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    index, err := strconv.Atoi(params[2])
    if err != nil {
        fmt.Println("Ошибка: неверный индекс")
        return
    }
    list, exists := forwardLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    if err := list.RemoveAfter(index); err != nil {
        fmt.Printf("Ошибка: %v\n", err)
        return
    }
    saveToFile()
    fmt.Printf("Элемент после индекса %d удален из списка '%s'\n", index, name)
}

func FSEARCH(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    value := params[2]
    list, exists := forwardLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    position := list.FindPosition(value)
    if position != -1 {
        fmt.Printf("Значение найдено на позиции %d\n", position)
    } else {
        fmt.Println("Значение не найдено")
    }
}

func LCREATE(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    doubleLists[name] = structgo.NewDoubleList()
    saveToFile()
    fmt.Printf("Двусвязный список '%s' создан\n", name)
}

func LPUSHHEAD(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    value := params[2]
    list, exists := doubleLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    list.PushHead(value)
    saveToFile()
    fmt.Printf("Элемент добавлен в голову списка '%s'\n", name)
}

func LPUSHTAIL(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    value := params[2]
    list, exists := doubleLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    list.PushTail(value)
    saveToFile()
    fmt.Printf("Элемент добавлен в хвост списка '%s'\n", name)
}

func LINSERTBEFORE(params []string) {
    if len(params) < 4 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    index, err := strconv.Atoi(params[2])
    if err != nil {
        fmt.Println("Ошибка: неверный индекс")
        return
    }
    value := params[3]
    list, exists := doubleLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    if err := list.InsertBefore(index, value); err != nil {
        fmt.Printf("Ошибка: %v\n", err)
        return
    }
    saveToFile()
    fmt.Printf("Элемент вставлен перед индексом %d в списке '%s'\n", index, name)
}

func LINSERTAFTER(params []string) {
    if len(params) < 4 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    index, err := strconv.Atoi(params[2])
    if err != nil {
        fmt.Println("Ошибка: неверный индекс")
        return
    }
    value := params[3]
    list, exists := doubleLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    if err := list.InsertAfter(index, value); err != nil {
        fmt.Printf("Ошибка: %v\n", err)
        return
    }
    saveToFile()
    fmt.Printf("Элемент вставлен после индекса %d в списке '%s'\n", index, name)
}

func LDELHEAD(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    list, exists := doubleLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    list.RemoveHead()
    saveToFile()
    fmt.Printf("Голова списка '%s' удалена\n", name)
}

func LDELTAIL(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    list, exists := doubleLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    list.RemoveTail()
    saveToFile()
    fmt.Printf("Хвост списка '%s' удален\n", name)
}

func LDELBEFORE(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    index, err := strconv.Atoi(params[2])
    if err != nil {
        fmt.Println("Ошибка: неверный индекс")
        return
    }
    list, exists := doubleLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    if err := list.RemoveBefore(index); err != nil {
        fmt.Printf("Ошибка: %v\n", err)
        return
    }
    saveToFile()
    fmt.Printf("Элемент перед индексом %d удален из списка '%s'\n", index, name)
}

func LDELAFTER(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    index, err := strconv.Atoi(params[2])
    if err != nil {
        fmt.Println("Ошибка: неверный индекс")
        return
    }
    list, exists := doubleLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    if err := list.RemoveAfter(index); err != nil {
        fmt.Printf("Ошибка: %v\n", err)
        return
    }
    saveToFile()
    fmt.Printf("Элемент после индекса %d удален из списка '%s'\n", index, name)
}

func LSEARCH(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    value := params[2]
    list, exists := doubleLists[name]
    if !exists {
        fmt.Printf("Ошибка: список '%s' не найден\n", name)
        return
    }
    if list.Contains(value) {
        fmt.Println("Значение найдено")
    } else {
        fmt.Println("Значение не найдено")
    }
}

func SCREATE(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    stacks[name] = structgo.NewStack()
    saveToFile()
    fmt.Printf("Стек '%s' создан\n", name)
}

func SPUSH(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    value := params[2]
    stack, exists := stacks[name]
    if !exists {
        fmt.Printf("Ошибка: стек '%s' не найден\n", name)
        return
    }
    stack.Push(value)
    saveToFile()
    fmt.Printf("Элемент добавлен в стек '%s'\n", name)
}

func SPOP(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    stack, exists := stacks[name]
    if !exists {
        fmt.Printf("Ошибка: стек '%s' не найден\n", name)
        return
    }
    if stack.Empty() {
        fmt.Println("Стек пуст")
        return
    }
    value := stack.Pop()
    saveToFile()
    fmt.Printf("Верхний элемент стека '%s': %s\n", name, value)
}

func SPEEK(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    stack, exists := stacks[name]
    if !exists {
        fmt.Printf("Ошибка: стек '%s' не найден\n", name)
        return
    }
    if stack.Empty() {
        fmt.Println("Стек пуст")
        return
    }
    value := stack.Peek()
    fmt.Printf("Верхний элемент стека '%s': %s\n", name, value)
}

func QCREATE(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    queues[name] = structgo.NewQueue()
    saveToFile()
    fmt.Printf("Очередь '%s' создана\n", name)
}

func QPUSH(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    value := params[2]
    queue, exists := queues[name]
    if !exists {
        fmt.Printf("Ошибка: очередь '%s' не найдена\n", name)
        return
    }
    queue.Push(value)
    saveToFile()
    fmt.Printf("Элемент добавлен в очередь '%s'\n", name)
}

func QPOP(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    queue, exists := queues[name]
    if !exists {
        fmt.Printf("Ошибка: очередь '%s' не найдена\n", name)
        return
    }
    if queue.Empty() {
        fmt.Println("Очередь пуста")
        return
    }
    value := queue.Peek()
    queue.Pop()
    saveToFile()
    fmt.Printf("Первый элемент очереди '%s': %s\n", name, value)
}

func QPEEK(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    queue, exists := queues[name]
    if !exists {
        fmt.Printf("Ошибка: очередь '%s' не найдена\n", name)
        return
    }
    if queue.Empty() {
        fmt.Println("Очередь пуста")
        return
    }
    value := queue.Peek()
    fmt.Printf("Первый элемент очереди '%s': %s\n", name, value)
}

func HCREATE_CHAIN(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    capacity := 10
    if len(params) > 2 {
        if cap, err := strconv.Atoi(params[2]); err == nil {
            capacity = cap
        }
    }
    hashTablesChain[name] = structgo.NewHTable(capacity)
    saveToFile()
    fmt.Printf("Хэш-таблица (цепочки) '%s' создана\n", name)
}

func HINSERT_CHAIN(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    key := params[2]
    value := 0
    if len(params) > 3 {
        if val, err := strconv.Atoi(params[3]); err == nil {
            value = val
        }
    }
    ht, exists := hashTablesChain[name]
    if !exists {
        fmt.Printf("Ошибка: хэш-таблица '%s' не найдена\n", name)
        return
    }
    if ht.Insert(key, value) {
        saveToFile()
        fmt.Printf("Элемент добавлен в хэш-таблицу '%s'\n", name)
    } else {
        fmt.Println("Ключ уже существует")
    }
}

func HREMOVE_CHAIN(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    key := params[2]
    ht, exists := hashTablesChain[name]
    if !exists {
        fmt.Printf("Ошибка: хэш-таблица '%s' не найдена\n", name)
        return
    }
    if ht.Remove(key) {
        saveToFile()
        fmt.Printf("Элемент удален из хэш-таблицы '%s'\n", name)
    } else {
        fmt.Println("Ключ не найден")
    }
}

func HCONTAINS_CHAIN(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    key := params[2]
    ht, exists := hashTablesChain[name]
    if !exists {
        fmt.Printf("Ошибка: хэш-таблица '%s' не найдена\n", name)
        return
    }
    if ht.Contains(key) {
        fmt.Println("Ключ найден")
    } else {
        fmt.Println("Ключ не найден")
    }
}

func HGET_CHAIN(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    key := params[2]
    ht, exists := hashTablesChain[name]
    if !exists {
        fmt.Printf("Ошибка: хэш-таблица '%s' не найдена\n", name)
        return
    }
    value, found := ht.GetValue(key)
    if found {
        fmt.Printf("Значение: %d\n", value)
    } else {
        fmt.Println("Ключ не найден")
    }
}

func HSIZE_CHAIN(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    ht, exists := hashTablesChain[name]
    if !exists {
        fmt.Printf("Ошибка: хэш-таблица '%s' не найдена\n", name)
        return
    }
    fmt.Println(ht.GetSize())
}

func HPRINT_CHAIN(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    ht, exists := hashTablesChain[name]
    if !exists {
        fmt.Printf("Ошибка: хэш-таблица '%s' не найдена\n", name)
        return
    }
    ht.PrintTable()
}

func HCREATE_OA(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    capacity := 10
    if len(params) > 2 {
        if cap, err := strconv.Atoi(params[2]); err == nil {
            capacity = cap
        }
    }
    hashTablesOA[name] = structgo.NewOATable(capacity)
    saveToFile()
    fmt.Printf("Хэш-таблица (открытая адресация) '%s' создана\n", name)
}

func HINSERT_OA(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    key := params[2]
    value := 0
    if len(params) > 3 {
        if val, err := strconv.Atoi(params[3]); err == nil {
            value = val
        }
    }
    ht, exists := hashTablesOA[name]
    if !exists {
        fmt.Printf("Ошибка: хэш-таблица '%s' не найдена\n", name)
        return
    }
    if ht.InsertOA(key, value) {
        saveToFile()
        fmt.Printf("Элемент добавлен в хэш-таблицу '%s'\n", name)
    } else {
        fmt.Println("Ключ уже существует или таблица полна")
    }
}

func HREMOVE_OA(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    key := params[2]
    ht, exists := hashTablesOA[name]
    if !exists {
        fmt.Printf("Ошибка: хэш-таблица '%s' не найдена\n", name)
        return
    }
    if ht.RemoveOA(key) {
        saveToFile()
        fmt.Printf("Элемент удален из хэш-таблицы '%s'\n", name)
    } else {
        fmt.Println("Ключ не найден")
    }
}

func HCONTAINS_OA(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    key := params[2]
    ht, exists := hashTablesOA[name]
    if !exists {
        fmt.Printf("Ошибка: хэш-таблица '%s' не найдена\n", name)
        return
    }
    if ht.ContainsOA(key) {
        fmt.Println("Ключ найден")
    } else {
        fmt.Println("Ключ не найден")
    }
}

func HGET_OA(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    key := params[2]
    ht, exists := hashTablesOA[name]
    if !exists {
        fmt.Printf("Ошибка: хэш-таблица '%s' не найдена\n", name)
        return
    }
    value, found := ht.GetValueOA(key)
    if found {
        fmt.Printf("Значение: %d\n", value)
    } else {
        fmt.Println("Ключ не найден")
    }
}

func HSIZE_OA(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    ht, exists := hashTablesOA[name]
    if !exists {
        fmt.Printf("Ошибка: хэш-таблица '%s' не найдена\n", name)
        return
    }
    fmt.Println(ht.GetSizeOA())
}

func HPRINT_OA(params []string) {
    if len(params) < 2 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    ht, exists := hashTablesOA[name]
    if !exists {
        fmt.Printf("Ошибка: хэш-таблица '%s' не найдена\n", name)
        return
    }
    ht.PrintOATable()
}

func HRESIZE_OA(params []string) {
    if len(params) < 3 {
        fmt.Println("Ошибка: недостаточно параметров")
        return
    }
    name := params[1]
    newCapacity, err := strconv.Atoi(params[2])
    if err != nil {
        fmt.Println("Ошибка: неверный размер")
        return
    }
    ht, exists := hashTablesOA[name]
    if !exists {
        fmt.Printf("Ошибка: хэш-таблица '%s' не найдена\n", name)
        return
    }
    if ht.Resize(newCapacity) {
        saveToFile()
        fmt.Printf("Размер хэш-таблицы '%s' изменен на %d\n", name, newCapacity)
    } else {
        fmt.Println("Не удалось изменить размер")
    }
}

func HELP(params []string) {
    fmt.Println("Доступные команды:")
    fmt.Println("Массивы:")
    fmt.Println("  MCREATE <name> [capacity] - Создать массив")
    fmt.Println("  MPUSH <name> <value> - Добавить элемент в конец")
    fmt.Println("  MINSERT <name> <index> <value> - Вставить элемент по индексу")
    fmt.Println("  MDEL <name> <index> - Удалить элемент по индексу")
    fmt.Println("  MGET <name> <index> - Получить элемент по индексу")
    fmt.Println("  MSET <name> <index> <value> - Заменить элемент по индексу")
    fmt.Println("  MSIZE <name> - Получить размер массива")
    fmt.Println("  PRINT <name> - Вывести массив")
    fmt.Println("\nОдносвязные списки:")
    fmt.Println("  FCREATE <name> - Создать список")
    fmt.Println("  FPUSHHEAD <name> <value> - Добавить в голову")
    fmt.Println("  FPUSHTAIL <name> <value> - Добавить в хвост")
    fmt.Println("  FINSERTBEFORE <name> <index> <value> - Вставить перед индексом")
    fmt.Println("  FINSERTAFTER <name> <index> <value> - Вставить после индекса")
    fmt.Println("  FDELHEAD <name> - Удалить голову")
    fmt.Println("  FDELTAIL <name> - Удалить хвост")
    fmt.Println("  FDELBEFORE <name> <index> - Удалить перед индексом")
    fmt.Println("  FDELAFTER <name> <index> - Удалить после индекса")
    fmt.Println("  FSEARCH <name> <value> - Поиск по значению")
    fmt.Println("\nДвусвязные списки:")
    fmt.Println("  LCREATE <name> - Создать список")
    fmt.Println("  LPUSHHEAD <name> <value> - Добавить в голову")
    fmt.Println("  LPUSHTAIL <name> <value> - Добавить в хвост")
    fmt.Println("  LINSERTBEFORE <name> <index> <value> - Вставить перед индексом")
    fmt.Println("  LINSERTAFTER <name> <index> <value> - Вставить после индекса")
    fmt.Println("  LDELHEAD <name> - Удалить голову")
    fmt.Println("  LDELTAIL <name> - Удалить хвост")
    fmt.Println("  LDELBEFORE <name> <index> - Удалить перед индексом")
    fmt.Println("  LDELAFTER <name> <index> - Удалить после индекса")
    fmt.Println("  LSEARCH <name> <value> - Поиск по значению")
    fmt.Println("\nСтеки:")
    fmt.Println("  SCREATE <name> - Создать стек")
    fmt.Println("  SPUSH <name> <value> - Добавить элемент")
    fmt.Println("  SPOP <name> - Удалить и вернуть верхний элемент")
    fmt.Println("  SPEEK <name> - Посмотреть верхний элемент")
    fmt.Println("\nОчереди:")
    fmt.Println("  QCREATE <name> - Создать очередь")
    fmt.Println("  QPUSH <name> <value> - Добавить элемент")
    fmt.Println("  QPOP <name> - Удалить и вернуть первый элемент")
    fmt.Println("  QPEEK <name> - Посмотреть первый элемент")
    fmt.Println("\nХэш-таблицы (метод цепочек):")
    fmt.Println("  HCREATE_CHAIN <name> [capacity] - Создать таблицу")
    fmt.Println("  HINSERT_CHAIN <name> <key> [value] - Добавить элемент")
    fmt.Println("  HREMOVE_CHAIN <name> <key> - Удалить элемент")
    fmt.Println("  HCONTAINS_CHAIN <name> <key> - Проверить наличие")
    fmt.Println("  HGET_CHAIN <name> <key> - Получить значение")
    fmt.Println("  HSIZE_CHAIN <name> - Получить размер")
    fmt.Println("  HPRINT_CHAIN <name> - Вывести таблицу")
    fmt.Println("\nХэш-таблицы (открытая адресация):")
    fmt.Println("  HCREATE_OA <name> [capacity] - Создать таблицу")
    fmt.Println("  HINSERT_OA <name> <key> [value] - Добавить элемент")
    fmt.Println("  HREMOVE_OA <name> <key> - Удалить элемент")
    fmt.Println("  HCONTAINS_OA <name> <key> - Проверить наличие")
    fmt.Println("  HGET_OA <name> <key> - Получить значение")
    fmt.Println("  HSIZE_OA <name> - Получить размер")
    fmt.Println("  HPRINT_OA <name> - Вывести таблицу")
    fmt.Println("  HRESIZE_OA <name> <newCapacity> - Изменить размер")
    fmt.Println("\nОбщие команды:")
    fmt.Println("  PRINT <name> - Вывести структуру")
    fmt.Println("  HELP - Справка")
    fmt.Println("  CLEAR - Очистить все данные")
}

func CLEAR(params []string) {
    arrays = make(map[string]*structgo.Array)
    forwardLists = make(map[string]*structgo.ForwardList)
    doubleLists = make(map[string]*structgo.DoubleList)
    stacks = make(map[string]*structgo.Stack)
    queues = make(map[string]*structgo.Queue)
    hashTablesChain = make(map[string]*structgo.HTable)
    hashTablesOA = make(map[string]*structgo.OATable)
    saveToFile()
    fmt.Println("Все данные очищены")
}

func initializeCommands() {
    commandHandlers["MCREATE"] = MCREATE
    commandHandlers["MPUSH"] = MPUSH
    commandHandlers["MINSERT"] = MINSERT
    commandHandlers["MDEL"] = MDEL
    commandHandlers["MGET"] = MGET
    commandHandlers["MSET"] = MSET
    commandHandlers["MSIZE"] = MSIZE
    commandHandlers["PRINT"] = PRINT
    commandHandlers["HELP"] = HELP
    commandHandlers["CLEAR"] = CLEAR
    commandHandlers["FCREATE"] = FCREATE
    commandHandlers["FPUSHHEAD"] = FPUSHHEAD
    commandHandlers["FPUSHTAIL"] = FPUSHTAIL
    commandHandlers["FINSERTBEFORE"] = FINSERTBEFORE
    commandHandlers["FINSERTAFTER"] = FINSERTAFTER
    commandHandlers["FDELHEAD"] = FDELHEAD
    commandHandlers["FDELTAIL"] = FDELTAIL
    commandHandlers["FDELBEFORE"] = FDELBEFORE
    commandHandlers["FDELAFTER"] = FDELAFTER
    commandHandlers["FSEARCH"] = FSEARCH
    commandHandlers["LCREATE"] = LCREATE
    commandHandlers["LPUSHHEAD"] = LPUSHHEAD
    commandHandlers["LPUSHTAIL"] = LPUSHTAIL
    commandHandlers["LINSERTBEFORE"] = LINSERTBEFORE
    commandHandlers["LINSERTAFTER"] = LINSERTAFTER
    commandHandlers["LDELHEAD"] = LDELHEAD
    commandHandlers["LDELTAIL"] = LDELTAIL
    commandHandlers["LDELBEFORE"] = LDELBEFORE
    commandHandlers["LDELAFTER"] = LDELAFTER
    commandHandlers["LSEARCH"] = LSEARCH
    commandHandlers["SCREATE"] = SCREATE
    commandHandlers["SPUSH"] = SPUSH
    commandHandlers["SPOP"] = SPOP
    commandHandlers["SPEEK"] = SPEEK
    commandHandlers["QCREATE"] = QCREATE
    commandHandlers["QPUSH"] = QPUSH
    commandHandlers["QPOP"] = QPOP
    commandHandlers["QPEEK"] = QPEEK
    commandHandlers["HCREATE_CHAIN"] = HCREATE_CHAIN
    commandHandlers["HINSERT_CHAIN"] = HINSERT_CHAIN
    commandHandlers["HREMOVE_CHAIN"] = HREMOVE_CHAIN
    commandHandlers["HCONTAINS_CHAIN"] = HCONTAINS_CHAIN
    commandHandlers["HGET_CHAIN"] = HGET_CHAIN
    commandHandlers["HSIZE_CHAIN"] = HSIZE_CHAIN
    commandHandlers["HPRINT_CHAIN"] = HPRINT_CHAIN
    commandHandlers["HCREATE_OA"] = HCREATE_OA
    commandHandlers["HINSERT_OA"] = HINSERT_OA
    commandHandlers["HREMOVE_OA"] = HREMOVE_OA
    commandHandlers["HCONTAINS_OA"] = HCONTAINS_OA
    commandHandlers["HGET_OA"] = HGET_OA
    commandHandlers["HSIZE_OA"] = HSIZE_OA
    commandHandlers["HPRINT_OA"] = HPRINT_OA
    commandHandlers["HRESIZE_OA"] = HRESIZE_OA
}

func processCommand(command string) {
    params := strings.Fields(command)
    if len(params) == 0 {
        return
    }
    cmd := strings.ToUpper(params[0])
    if handler, exists := commandHandlers[cmd]; exists {
        handler(params)
    } else {
        fmt.Printf("Ошибка: неизвестная команда '%s'\n", cmd)
        fmt.Println("Введите HELP для просмотра доступных команд")
    }
}

func readStringBinary(reader io.Reader) (string, error) {
    var strLen uint32
    if err := binary.Read(reader, binary.LittleEndian, &strLen); err != nil {
        if err == io.EOF {
            return "", nil
        }
        return "", err
    }
    if strLen > 0 {
        strBytes := make([]byte, strLen)
        if _, err := io.ReadFull(reader, strBytes); err != nil {
            return "", err
        }
        return string(strBytes), nil
    }
    return "", nil
}

func loadFromBinaryFile() error {
    filename := getFilenameWithExtension()
    file, err := os.Open(filename)
    if err != nil {
        return nil
    }
    defer file.Close()

    arrays = make(map[string]*structgo.Array)
    forwardLists = make(map[string]*structgo.ForwardList)
    doubleLists = make(map[string]*structgo.DoubleList)
    stacks = make(map[string]*structgo.Stack)
    queues = make(map[string]*structgo.Queue)
    hashTablesChain = make(map[string]*structgo.HTable)
    hashTablesOA = make(map[string]*structgo.OATable)

    var arrayCount uint32
    if err := binary.Read(file, binary.LittleEndian, &arrayCount); err != nil {
        if err == io.EOF {
            return nil
        }
        return err
    }

    for i := uint32(0); i < arrayCount; i++ {
        typeStr, _ := readStringBinary(file)
        name, _ := readStringBinary(file)
        
        if typeStr == "ARRAY" {
            arr := structgo.NewArray(1)
            arr.ReadFromBinaryFile(file)
            arrays[name] = arr
        }
    }

    var flistCount uint32
    if err := binary.Read(file, binary.LittleEndian, &flistCount); err != nil {
        if err == io.EOF {
            return nil
        }
        return err
    }

    for i := uint32(0); i < flistCount; i++ {
        typeStr, _ := readStringBinary(file)
        name, _ := readStringBinary(file)
        
        if typeStr == "ONELIST" {
            list := structgo.NewForwardList()
            list.ReadFromBinaryFile(file)
            forwardLists[name] = list
        }
    }

    var dlistCount uint32
    if err := binary.Read(file, binary.LittleEndian, &dlistCount); err != nil {
        if err == io.EOF {
            return nil
        }
        return err
    }

    for i := uint32(0); i < dlistCount; i++ {
        typeStr, _ := readStringBinary(file)
        name, _ := readStringBinary(file)
        
        if typeStr == "TWOLIST" {
            list := structgo.NewDoubleList()
            list.ReadFromBinaryFile(file)
            doubleLists[name] = list
        }
    }

    var stackCount uint32
    if err := binary.Read(file, binary.LittleEndian, &stackCount); err != nil {
        if err == io.EOF {
            return nil
        }
        return err
    }

    for i := uint32(0); i < stackCount; i++ {
        typeStr, _ := readStringBinary(file)
        name, _ := readStringBinary(file)
        
        if typeStr == "STACK" {
            stack := structgo.NewStack()
            stack.ReadFromBinaryFile(file)
            stacks[name] = stack
        }
    }

    var queueCount uint32
    if err := binary.Read(file, binary.LittleEndian, &queueCount); err != nil {
        if err == io.EOF {
            return nil
        }
        return err
    }

    for i := uint32(0); i < queueCount; i++ {
        typeStr, _ := readStringBinary(file)
        name, _ := readStringBinary(file)
        
        if typeStr == "QUEUE" {
            queue := structgo.NewQueue()
            queue.ReadFromBinaryFile(file)
            queues[name] = queue
        }
    }

    var hashChainCount uint32
    if err := binary.Read(file, binary.LittleEndian, &hashChainCount); err != nil {
        if err == io.EOF {
            return nil
        }
        return err
    }

    for i := uint32(0); i < hashChainCount; i++ {
        typeStr, _ := readStringBinary(file)
        name, _ := readStringBinary(file)
        
        if typeStr == "HASH_CHAIN" {
            ht := structgo.NewHTable(1)
            ht.ReadFromBinaryFile(file)
            hashTablesChain[name] = ht
        }
    }

    var hashOACount uint32
    if err := binary.Read(file, binary.LittleEndian, &hashOACount); err != nil {
        if err == io.EOF {
            return nil
        }
        return err
    }

    for i := uint32(0); i < hashOACount; i++ {
        typeStr, _ := readStringBinary(file)
        name, _ := readStringBinary(file)
        
        if typeStr == "HASH_OA" {
            ht := structgo.NewOATable(1)
            ht.ReadFromBinaryFile(file)
            hashTablesOA[name] = ht
        }
    }

    return nil
}

func loadFromTextFile() error {
    filename := getFilenameWithExtension()
    file, err := os.Open(filename)
    if err != nil {
        return nil
    }
    defer file.Close()
    scanner := bufio.NewScanner(file)

    arrays = make(map[string]*structgo.Array)
    forwardLists = make(map[string]*structgo.ForwardList)
    doubleLists = make(map[string]*structgo.DoubleList)
    stacks = make(map[string]*structgo.Stack)
    queues = make(map[string]*structgo.Queue)
    hashTablesChain = make(map[string]*structgo.HTable)
    hashTablesOA = make(map[string]*structgo.OATable)

    for scanner.Scan() {
        line := scanner.Text()
        parts := strings.Fields(line)
        if len(parts) < 2 {
            continue
        }

        switch parts[0] {
        case "ARRAYS":
            continue
        case "ARRAY":
            if len(parts) < 3 {
                continue
            }
            name := parts[1]
            size, _ := strconv.Atoi(parts[2])
            arr := structgo.NewArray(size)
            if len(parts) > 3 {
                for j := 3; j < len(parts); j++ {
                    arr.Push(parts[j])
                }
            }
            arrays[name] = arr
        }
    }

    return nil
}

func loadFromFile() {
    if currFilename == "" {
        return
    }
    
    filename := getFilenameWithExtension()
    if _, err := os.Stat(filename); os.IsNotExist(err) {
        return
    }

    var err error
    if fileFormat == BINARY {
        err = loadFromBinaryFile()
    } else {
        err = loadFromTextFile()
    }
    
    if err != nil {
        fmt.Printf("Ошибка загрузки: %v\n", err)
    }
}

func main() {
    var queries []string
    initializeCommands()
    args := os.Args[1:]
    for i := 0; i < len(args); i++ {
        arg := args[i]
        switch arg {
        case "--file":
            if i+1 < len(args) {
                currFilename = args[i+1]
                i++
            }
        case "--query":
            if i+1 < len(args) {
                queries = append(queries, args[i+1])
                i++
            }
        case "--binary":
            fileFormat = BINARY
        case "--txt":
            fileFormat = TEXT
        }
    }
    if currFilename != "" {
        loadFromFile()
    }
    for _, query := range queries {
        processCommand(query)
    }
    if len(queries) == 0 {
        fmt.Println("Введите команду (HELP для справки, EXIT для выхода):")
        scanner := bufio.NewScanner(os.Stdin)
        fmt.Print("> ")
        for scanner.Scan() {
            command := scanner.Text()
            if strings.ToUpper(command) == "EXIT" {
                break
            }
            processCommand(command)
            fmt.Print("> ")
        }
    }
}

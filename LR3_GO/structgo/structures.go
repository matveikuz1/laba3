package structgo

type Serializable interface {
    SerializeText() ([]byte, error)
    DeserializeText(data []byte) error
    SerializeBinary() ([]byte, error)
    DeserializeBinary(data []byte) error
    SaveToFile(filename string, binary bool) error
    LoadFromFile(filename string, binary bool) error
}

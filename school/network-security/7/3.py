import boto3
import json

def compare_faces():

    client=boto3.client('rekognition')

    target_image=open('3-1.jpg','rb')
    source_image=open('3-2.jpg','rb')
    response = client.compare_faces(TargetImage={'Bytes':target_image.read()}, SourceImage={'Bytes':source_image.read()})

    for faceMatch in response['FaceMatches']:
        print(faceMatch['Similarity'])
        

    return len(response['FaceMatches'])

def main():
    face_count=compare_faces()


if __name__ == "__main__":
    main()

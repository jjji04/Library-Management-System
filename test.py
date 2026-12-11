import subprocess
cases=[('통합 시연',open('demo_input.txt').read(),['예약 1순위 회원 1002 안내','예약 1순위 회원만 대출 가능','되돌리기 완료','2순위: 회원 1003']),('등록/삭제/검색','1\n1\n106\n테스트\n1\n1\n106\n2\n1\n106\n2\n2\n없는제목\n1\n2\n103\n1\n3\n0\n',['등록 완료','중복 번호 거부','일치하는 도서 없음','삭제 완료','106 | 테스트']),('예약/반납 취소','3\n1\n103\n1\n4\n1\n103\n2\n4\n1\n103\n2\n5\n4\n2\n103\n3\n2\n103\n5\n2\n1\n103\n5\n5\n0\n',['중복 예약 거부','예약 없음','103 | 자료구조 | 대출 중','되돌릴 기록 없음']),('입력 검증','abc\n-1\n99\n0\n',['올바른 정수를 입력하세요','없는 메뉴'])]
for name,inp,expected in cases:
 p=subprocess.run(['./library'],input=inp,text=True,capture_output=True,check=True)
 assert all(x in p.stdout for x in expected), (name,p.stdout)
 print(name+': PASS')
